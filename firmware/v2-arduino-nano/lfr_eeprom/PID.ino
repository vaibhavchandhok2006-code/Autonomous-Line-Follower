float D_filtered = 0;

void PID_Controller() {
  // 1. Line Loss Recovery: pivot back toward the last edge that saw the line
  if (count == 0) {
    if (last_dir == -1) {
      motor(turn_speed,-turn_speed);
    } else {
      motor(-turn_speed, turn_speed);
    }
    return;
  }

  // Update last_dir whenever the line is clearly left or right of center
  if (line_position <= 35) {
    last_dir = -1;
  } else if (line_position >= 55) {
    last_dir = 1;
  }

  // 2. Center Deadband: suppress binary quantization jitter between -5, 0, and +5
  int effective_error = (abs(error) <= 5) ? 0 : error;

  // 3. PID Calculation using effective_error
 P = effective_error;
I = constrain(I + effective_error, -500, 500);

int raw_D = effective_error - previous_error;
D_filtered = (D_filtered * 0.85) + raw_D; // Holds damping across ~15-20 loop passes

PID_value = (kp * P) + (ki * I) + (kd * D_filtered);
previous_error = effective_error;

  // 4. Inverted steering signs verified on your chassis
  // Inside PID_Controller.ino, right before computing left_motor_speed & right_motor_speed:
int run_speed = (abs(effective_error) >= 15) ? 135 : base_speed;

int left_motor_speed  = constrain(run_speed + PID_value, -max_speed, max_speed);
int right_motor_speed = constrain(run_speed - PID_value, -max_speed, max_speed);
  motor(left_motor_speed, right_motor_speed);
}