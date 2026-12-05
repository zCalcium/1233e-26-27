#include "robot.h"
bool engaged = false;

Robot::Robot()
    // make sure commas and defs are in the right order, otherwise it won't compile
    : leftMotors({-11, -12}, pros::MotorGearset::blue),
      rightMotors({19, 20}, pros::MotorGearset::blue),
      cascade({-1, 7}, pros::MotorGearset::blue),
      ratchet({-2, 3}, pros::MotorGearset::blue),
      claw('A', false),
      verticalEnc(18),
      imu(5),
      vertical(&verticalEnc, 2, -0.5), // encoder, wheel diameter, offset

      drivetrain(&leftMotors, &rightMotors,
                 11.5, // track width, inches
                 lemlib::Omniwheel::NEW_325,
                 360,  // drivetrain rpm
                 2),   // horizontal drift

      // kP, kI, kD, windup, small error, small timeout, large error, large timeout, slew
      linearController(13.1, 0, 80, 0, 0.25, 100, 0.5, 300, 0),
      angularController(2.05, 0, 15, 0, 0.5, 200, 1, 500, 20),

      // vertical 1, vertical 2, horizontal 1, horizontal 2, imu
      sensors(&vertical, nullptr, nullptr, nullptr, &imu),

      // deadband, minimum output, curve gain
      throttleCurve(3, 10, 1.019),
      steerCurve(3, 10, 1.019),

      chassis(drivetrain, linearController, angularController, sensors,
              &throttleCurve, &steerCurve)
{
}
void Robot::resetCascade() {
    cascade.move_absolute(0, -600);
}
void Robot::toggleClaw() {
    if (engaged) {
		claw.set_value(false);
		engaged = false;
	}
	else {
		claw.set_value(true);
		engaged = true;
	}
}
void Robot::moveAndTurn(double x, double y, double timeoutLat, double angleX, double angleY, double timeoutTurn, double maxSpeed, double maxTurnSpeed, bool forwards) {
    chassis.moveToPoint(x, y, timeoutLat, {.forwards = forwards, .maxSpeed = maxSpeed}, false);
    chassis.turnToPoint(angleX, angleY, timeoutTurn, {.forwards = forwards, .maxSpeed = maxTurnSpeed}, false);
}