void muxSelect(int ch) {
  digitalWrite(s0, (ch & 0x01) ? HIGH : LOW);
  digitalWrite(s1, (ch & 0x02) ? HIGH : LOW);
  digitalWrite(s2, (ch & 0x04) ? HIGH : LOW);
  delayMicroseconds(5);
}

void read_sensor() {
  for (int i = 0; i < 8; i++) {
    muxSelect(i);
    sensor_raw[i] = analogRead(SIG_pin);
    if (line_reads_high) {
      sensor[i] = (sensor_raw[i] > sensor_threshold[i]) ? 1 : 0;
    } else {
      sensor[i] = (sensor_raw[i] < sensor_threshold[i]) ? 1 : 0;
    }
  }

  // Find contiguous groups of 1s and pick the group closest to current line_position
  int best_pos = line_position;
  int best_count = 0;
  int min_dist = 999;

  int i = 0;
  while (i < 8) {
    if (sensor[i] == 1) {
      int grp_sum = 0;
      int grp_count = 0;
      while (i < 8 && sensor[i] == 1) {
        grp_sum += sensor_weight[i];
        grp_count++;
        i++;
      }
      int grp_pos = grp_sum / grp_count;
      int dist = abs(grp_pos - line_position);
      if (dist < min_dist) {
        min_dist = dist;
        best_pos = grp_pos;
        best_count = grp_count;
      }
    } else {
      i++;
    }
  }

  count = best_count;
if (best_count > 0 && (min_dist <= 12 || best_count >= 3)) {
    count = best_count;
    line_position = best_pos;
    error = 45 - line_position;
  } else {
    count = 0;
  }
}