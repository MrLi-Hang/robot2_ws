void motor_bridge_poll(void) {
  if (g_session_id == 0U || !ros_bridge_is_active()) return;
  const uint32_t now = millis();
  publish_events();
  param_bridge_poll();
  publish_motion(now);
  fill_state();
  const uint32_t fingerprint = status_fingerprint();
  if (!g_have_sent_status || fingerprint != g_sent_status_fingerprint) g_status_dirty = true;
  const bool periodic_due = (uint32_t)(now - g_status_tick) >= FIRMWARE_STATUS_REPORT_PERIOD_MS;
  const bool change_due = g_status_dirty && (uint32_t)(now - g_status_tick) >= kStatusMinIntervalMs;
  if (!periodic_due && !change_due) return;
  g_status_tick = now;
  g_state_msg.sequence = ++g_status_sequence;
  serial_transport_send_begin();
  const rcl_ret_t rc = rcl_publish(&g_state_pub, &g_state_msg, nullptr);
  serial_transport_send_end();
  note_publish(rc);
  if (rc == RCL_RET_OK) {
    g_sent_status_fingerprint = fingerprint;
    g_have_sent_status = true;
    g_status_dirty = false;
  }
}
