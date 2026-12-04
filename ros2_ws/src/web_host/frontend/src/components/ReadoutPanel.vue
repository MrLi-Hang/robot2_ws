<script setup lang="ts">
import { computed, nextTick, onBeforeUnmount, onMounted, ref, watch } from "vue";
import { initialized, runtime, snapshot, statusRevision } from "../runtime";
import { getSpringTorqueLimit, orderedMotorIds, store } from "../core/store";

const props = defineProps<{ active: boolean }>();
const root = ref<HTMLElement>();
const error = ref("");
const controller = new AbortController();
let release: (() => void) | undefined;

const springInput = ref("0");
const batchSpringInput = ref("0");
const springBusy = ref(false);
const springMessage = ref("");

const motorIds = computed(() => {
  void statusRevision.value;
  const fromModel = [...new Set<number>(
    (store.modelTransmissions?.groups || [])
      .flatMap((g: any) => (g.motors || []).map((m: any) => Number(m.id))),
  )].filter(id => Number.isInteger(id) && id >= 1 && id <= 64).sort((a, b) => a - b);
  return fromModel.length ? fromModel : orderedMotorIds();
});

const selectedMotorId = computed(() => {
  void statusRevision.value;
  if (store.selectedId && motorIds.value.includes(store.selectedId)) return store.selectedId;
  return motorIds.value[0] || 0;
});

const selectedMotorInfo = computed(() => {
  void statusRevision.value;
  const id = selectedMotorId.value;
  if (!id) return "";
  const topo = store.motors.get(id)?.topo;
  const kp = store.modelTransmissions?.policy_defaults?.[id]?.kp;
  const parts = [`m${id}`];
  if (topo?.model_name) parts.push(topo.model_name);
  if (Number.isFinite(kp)) parts.push(`默认kp=${kp}`);
  return parts.join(" · ");
});

const activeSpringCaps = computed(() => {
  void statusRevision.value;
  return [...store.springTorqueLimits.entries()]
    .filter(([, v]) => Number.isFinite(v) && v > 0)
    .sort((a, b) => a[0] - b[0]);
});

watch(selectedMotorId, (id) => {
  springInput.value = id ? String(getSpringTorqueLimit(id)) : "0";
}, { immediate: true });

function onSelectMotor(event: Event) {
  const id = Number((event.target as HTMLSelectElement).value);
  if (Number.isInteger(id) && id > 0) runtime.selectMotor(id);
}

async function applySelectedSpring() {
  const id = selectedMotorId.value;
  if (!id || springBusy.value) return;
  const val = Number(springInput.value);
  if (!Number.isFinite(val) || val < 0) {
    springMessage.value = "请输入 ≥ 0 的力矩上限（0 表示关闭）";
    return;
  }
  springBusy.value = true;
  springMessage.value = "";
  try {
    const res = await runtime.setSpringTorqueLimit(id, val);
    springMessage.value = res.savedOnly
      ? (val > 0 ? `已保存 m${id} 上限 ${val} N·m（使能后生效）` : `已清除 m${id} 独立弹簧上限`)
      : (val > 0 ? `已下发 m${id} 弹簧上限 ${val} N·m` : `已关闭 m${id} 独立弹簧限幅`);
  } catch (e) {
    springMessage.value = e instanceof Error ? e.message : String(e);
  } finally {
    springBusy.value = false;
  }
}

async function applyBatchSpring(limitVal?: number) {
  if (springBusy.value) return;
  const val = limitVal !== undefined ? limitVal : Number(batchSpringInput.value);
  if (!Number.isFinite(val) || val < 0) {
    springMessage.value = "请输入 ≥ 0 的力矩上限（0 表示关闭）";
    return;
  }
  if (limitVal !== undefined) batchSpringInput.value = String(val);
  springBusy.value = true;
  springMessage.value = "";
  try {
    const res = await runtime.setAllSpringTorqueLimits(val);
    if (selectedMotorId.value) springInput.value = String(getSpringTorqueLimit(selectedMotorId.value));
    springMessage.value = res.savedOnly
      ? (val > 0 ? `已保存全部上限 ${val} N·m（使能后生效）` : "已清空全部独立弹簧上限")
      : (val > 0 ? `已对 ${res.applied} 台已使能电机下发上限 ${val} N·m` : `已关闭 ${res.applied} 台电机独立弹簧限幅`);
  } catch (e) {
    springMessage.value = e instanceof Error ? e.message : String(e);
  } finally {
    springBusy.value = false;
  }
}

onMounted(async () => {
  try {
    if (root.value) {
      release = await runtime.mountPanel(
        "readout",
        root.value,
        () => props.active,
        controller.signal,
      );
    }
  } catch (reason) {
    error.value = reason instanceof Error ? reason.message : String(reason);
  }
});

watch(
  () => props.active,
  async () => {
    await nextTick();
    runtime.wake();
  },
);

onBeforeUnmount(() => {
  controller.abort();
  release?.();
});
</script>

<template>
  <section v-show="active" data-workbench-panel="readout" class="legacy-panel">
    <div v-if="error" class="panel-error" role="alert">
      readout 加载失败：{{ error }}
    </div>
    <div ref="root" class="panel-content">
      <details class="card" data-fold="spring-limit" open>
        <summary><span>弹簧阻抗上限（独立可调）</span><span class="spacer" /><span class="sum">{{ activeSpringCaps.length ? `${activeSpringCaps.length} 台已设` : '0=仅总限幅' }}</span></summary>
        <div class="spring-limit-box" style="display:flex;flex-direction:column;gap:8px;padding:6px 2px 2px;">
          <div style="display:flex;align-items:center;gap:6px;flex-wrap:wrap;">
            <select aria-label="选择电机" :value="selectedMotorId" :disabled="!motorIds.length || springBusy" @change="onSelectMotor" style="min-width:74px;">
              <option v-if="!motorIds.length" value="0">无电机</option>
              <option v-for="id in motorIds" :key="id" :value="id">m{{ id }}</option>
            </select>
            <input v-model="springInput" aria-label="单电机弹簧上限" type="number" min="0" step="0.5" placeholder="N·m" :disabled="!selectedMotorId || springBusy" style="width:76px;" />
            <span class="tiny muted">N·m</span>
            <button type="button" class="tiny-btn secondary" :disabled="!initialized || !selectedMotorId || springBusy" @click="applySelectedSpring">应用</button>
          </div>
          <div v-if="selectedMotorInfo" class="tiny muted">{{ selectedMotorInfo }}（0=不额外限弹簧，按总力矩非对称预算）</div>
          <div style="display:flex;align-items:center;gap:6px;flex-wrap:wrap;">
            <span class="tiny muted">全部</span>
            <input v-model="batchSpringInput" aria-label="全部电机弹簧上限" type="number" min="0" step="0.5" placeholder="N·m" :disabled="!motorIds.length || springBusy" style="width:76px;" />
            <button type="button" class="tiny-btn secondary" :disabled="!initialized || !motorIds.length || springBusy" @click="applyBatchSpring()">应用全部</button>
            <button type="button" class="tiny-btn secondary" :disabled="!initialized || !motorIds.length || springBusy" @click="applyBatchSpring(0)">清空上限</button>
          </div>
          <div v-if="springMessage || snapshot.connected === false" class="tiny muted" role="status">{{ springMessage || '未连接主机' }}</div>
          <div v-if="activeSpringCaps.length" class="tiny muted" style="line-height:1.4;">
            已设：{{ activeSpringCaps.map(([id, v]) => `m${id}:${v}`).join(' · ') }} N·m
          </div>
        </div>
      </details>
      <details class="card" data-fold="sel" open>
        <summary><span id="selTitle">电机状态</span><span class="spacer" /><span id="selSum" class="sum">--</span></summary>
        <div id="motorCards" class="motor-cards" hidden />
        <div class="table-wrap">
          <table class="jstates">
            <thead>
              <tr><th>ID</th><th class="num">位置</th><th class="num">力矩</th><th class="num">温度</th><th>状态</th></tr>
            </thead>
            <tbody id="selRows">
              <tr class="empty"><td colspan="5">等待 motor_topology…</td></tr>
            </tbody>
          </table>
        </div>
      </details>
    </div>
  </section>
</template>
