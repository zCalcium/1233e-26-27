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
    void moveAndTurn(double x, double y, double timeoutLat, double angleX, double angleY, double timeoutTurn, double maxSpeed, double maxTurnSpeed, bool forwards);

    pros::MotorGroup leftMotors;
    pros::MotorGroup rightMotors;
    pros::MotorGroup cascade;
    pros::MotorGroup ratchet;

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