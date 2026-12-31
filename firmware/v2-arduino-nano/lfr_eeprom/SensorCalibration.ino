void SensorCalibration() {
  digitalWrite(led, HIGH);

  for (int i = 0; i < 8; i++) {
    sensor_min[i] = 1023;
    sensor_max[i] = 0;
  }

  // 4-step in-place spin calibration (Left -> Center -> Right -> Center)
  int step_ms = 300;

  for (int sweep = 0; sweep < 3; sweep++) {
    motor(-cal_speed, cal_speed);
    sampleWindow(step_ms);

    motor(cal_speed, -cal_speed);
    sampleWindow(step_ms);

    motor(cal_speed, -cal_speed);
    sampleWindow(step_ms);

    motor(-cal_speed, cal_speed);
    sampleWindow(step_ms);
  }

  motor(0, 0);

  // Compute individual midpoint threshold for each sensor
  for (int i = 0; i < 8; i++) {
    sensor_threshold[i] = (sensor_min[i] + sensor_max[i]) / 2;
  }

  digitalWrite(led, LOW);
}

void sampleWindow(unsigned long duration) {
  unsigned long t0 = millis();
  while (millis() - t0 < duration) {
    for (int i = 0; i < 8; i++) {
      muxSelect(i);
      int val = analogRead(SIG_pin);
      if (val < sensor_min[i]) sensor_min[i] = val;
      if (val > sensor_max[i]) sensor_max[i] = val;
    }
  }
}