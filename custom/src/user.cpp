#include "vex.h"
#include "motor-control.h"
#include "../custom/include/autonomous.h"
#include "../custom/include/robot-config.h"

// Modify autonomous, driver, or pre-auton code below

void runAutonomous() {
  constexpr int auton_selected = 4;  // 4: distance PID, 5: turn PID
  switch(auton_selected) {
    case 1:
      exampleAuton();
      break;
    case 2:
      exampleAuton2();
      break;  
    case 3:
      redGoalRush();
      break;
    case 4:
      tuneDistancePID();
      break;
    case 5:
      tuneTurnPID();
      break;
    case 6:
      break;
    case 7:
      break;
    case 8:
      break;
    case 9:
      break;
  }
}

void runDriver() {
  constexpr int stick_deadband = 5;
  constexpr double volts_per_percent = 0.12;
  constexpr double lift_target_degrees = 325.5;
  static bool claw_open = false;
  bool r1_was_pressed = false;
  bool a_was_pressed = false;
  bool lift_moving_to_target = false;

  stopChassis(coast);
  heading_correction = false;
  lift.setStopping(hold);
  while (true) {
    int throttle = controller_1.Axis3.value();
    int turn = controller_1.Axis1.value();
    if (abs(throttle) < stick_deadband) throttle = 0;
    if (abs(turn) < stick_deadband) turn = 0;

    if (throttle == 0 && turn == 0) {
      stopChassis(coast);
    } else {
      // RW's chassis motor reversals already account for Override's drive sign.
      driveChassis((throttle + turn) * volts_per_percent,
                   (throttle - turn) * volts_per_percent);
    }

    const bool r1_pressed = controller_1.ButtonR1.pressing();
    if (r1_pressed && !r1_was_pressed) {
      claw_open = !claw_open;
      example_piston.set(claw_open);
    }
    r1_was_pressed = r1_pressed;

    const bool a_pressed = controller_1.ButtonA.pressing();
    if (controller_1.ButtonL1.pressing()) {
      lift_moving_to_target = false;
      lift.spin(fwd, 100, rpm);
    } else if (controller_1.ButtonL2.pressing()) {
      lift_moving_to_target = false;
      lift.spin(reverse, 80, rpm);
    } else if (a_pressed && !a_was_pressed) {
      lift_moving_to_target = true;
      lift.spinToPosition(lift_target_degrees, deg, 40, rpm, false);
    } else if (!lift_moving_to_target || (left_lift.isDone() && right_lift.isDone())) {
      lift_moving_to_target = false;
      lift.stop(hold);
    }
    a_was_pressed = a_pressed;

    if (controller_1.ButtonR2.pressing()) {
      right_toggle.spin(fwd, 12, volt);
      left_toggle.spin(reverse, 12, volt);
    } else {
      right_toggle.stop();
      left_toggle.stop();
    }

    wait(20, msec);
  }
}

void runPreAutonomous() {
    // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  
  // Calibrate inertial sensor
  inertial_sensor.calibrate();

  // Wait for the Inertial Sensor to calibrate
  while (inertial_sensor.isCalibrating()) {
    wait(10, msec);
  }

  double current_heading = inertial_sensor.heading();
  Brain.Screen.print(current_heading);
  
  // odom tracking
  resetChassis();
  if(using_horizontal_tracker && using_vertical_tracker) {
    thread odom = thread(trackXYOdomWheel);
  } else if (using_horizontal_tracker) {
    thread odom = thread(trackXOdomWheel);
  } else if (using_vertical_tracker) {
    thread odom = thread(trackYOdomWheel);
  } else {
    thread odom = thread(trackNoOdomWheel);
  }
}
