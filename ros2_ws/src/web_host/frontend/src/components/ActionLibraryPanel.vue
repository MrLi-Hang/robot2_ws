<script setup lang="ts">
import { nextTick, onBeforeUnmount, onMounted, ref, watch } from "vue";
import { runtime } from "../runtime";

const props = defineProps<{ active: boolean }>();
const root = ref<HTMLElement>();
const error = ref("");
const controller = new AbortController();
let release: (() => void) | undefined;

onMounted(async () => {
  try {
    if (root.value) {
      release = await runtime.mountPanel(
        "actionLibrary",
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
  <section v-show="active" data-workbench-panel="actionLibrary" class="legacy-panel">
    <div v-if="error" class="panel-error" role="alert">
      actionLibrary 加载失败：{{ error }}
    </div>
    <div ref="root" class="panel-content">
      <details class="card" data-fold="actionLibrary" open>
        <summary>动作库<span id="actHint" class="info-badge" tabindex="0" aria-label="动作播放说明">!</span><span class="spacer" /><span id="actionSummary" class="sum">--</span></summary>
        <div class="sim-panel">
          <div class="ctrl-row wrap">
            <label class="check" title="播完自动从头再播，直到点停止">
              <input id="actLoop" type="checkbox" /> 循环
            </label>
            <label class="check" title="动作正常播完后平滑回到全零初始位并保持（手动停止或异常时不会自动回零）">
              <input id="actReturnZero" type="checkbox" checked /> 播完回零
            </label>
            <label class="check" title="调整动作播放倍速（不会突破主机关节速度限位；起点引导在降速时同步放慢，加速时不缩短）">
              速度
              <select id="actSpeed" aria-label="播放速度">
                <option value="0.25">0.25x</option>
                <option value="0.5">0.5x</option>
                <option value="0.75">0.75x</option>
                <option value="1" selected>1.0x</option>
                <option value="1.25">1.25x</option>
                <option value="1.5">1.5x</option>
                <option value="2">2.0x</option>
              </select>
            </label>
            <span class="spacer" />
            <input id="actFile" type="file" accept=".json,application/json" />
            <button id="btnActImport" class="secondary">导入到动作库</button>
            <button id="btnActZero" class="secondary" title="按安全速度平滑回到初始零位并保持">回初始位</button>
            <button id="btnActStop" class="danger" disabled>停止</button>
          </div>
          <div id="actRegionBar" class="act-region-group">
            <span id="actRegionLabel" class="act-region-label">播放部位（0 / 0 轴）</span>
            <div id="actRegionPresets" class="act-region-presets" />
            <span class="act-region-divider" aria-hidden="true" />
            <div id="actRegionChips" class="act-region-chips" />
          </div>
          <div id="actResult" class="result tiny" role="status" aria-live="polite" />
          <div id="actList" class="act-list" />
        </div>
      </details>
    </div>
  </section>
</template>
