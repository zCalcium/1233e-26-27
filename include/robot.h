#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/apix.h"

#ifndef ROBOT_E
#define ROBOT_E
class Robot {
public:
    Robot();

    void resetCascade();
    void toggleClaw();

    pros::MotorGroup leftMotors;
    pros::MotorGroup rightMotors;
    pros::MotorGroup cascade;

    pros::adi::Pneumatics claw;

    pros::Rotation verticalEnc;
    pros::Imu imu;

    lemlib::TrackingWheel vertical;
    lemlib::Drivetrain drivetrain;
    lemlib::ControllerSettings linearController;
    lemlib::ControllerSettings angularController;
    lemlib::OdomSensors sensors;
    lemlib::ExpoDriveCurve throttleCurve;
    lemlib::ExpoDriveCurve steerCurve;
    lemlib::Chassis chassis;
};
#endif // ROBOT_E