#include "autons.h"
#include <memory>
#include "main.h"
#include "robot.h"

Autons::Autons(std::shared_ptr<Robot> robot) : robot(std::move(robot)) {}

void Autons::redRight() {
    // 3 pins
	robot->chassis.setPose(0, -68, 0);

	// toggle

	robot->chassis.moveToPoint(0, -64, 1000, {.maxSpeed = 100}, false);
	robot->chassis.moveToPoint(0, -68, 1000, {.forwards = false, .maxSpeed = 100}, false);
	robot->chassis.moveToPoint(0, -64, 1000, {.maxSpeed = 100}, false);
	robot->chassis.moveToPoint(0, -68, 1000, {.forwards = false, .maxSpeed = 100}, false);

	// drop preload

	robot->cascade.move_absolute(-100, 300);
	robot->chassis.moveToPose(26, -48, 90, 1000, {.maxSpeed = 100}, false);
	robot->ratchet.move(127);
	pros::delay(400);
	robot->cascade.move_absolute(0, 300);
	robot->ratchet.move(-127);

}
void Autons::redLeft() {
	robot->chassis.setPose(-33,-52,45);
	robot->chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
    robot->chassis.moveToPoint(-23, -42, 1000, {.maxSpeed = 60}, false);
	robot->chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	// drop pin
	robot->cascade.move_velocity(-100);
	pros::delay(400);
	robot->cascade.move_velocity(0);
	robot->toggleClaw();
	pros::delay(600);
	// setup for cup
	robot->chassis.moveToPoint(-32, -52, 700, {.forwards = false, .maxSpeed = 40}, false);
	pros::delay(100);
	robot->chassis.turnToPoint(-45, -44, 700, {.maxSpeed = 60}, false);
	pros::delay(400);
	robot->cascade.move_absolute(-100,300);
	pros::delay(450);
	// grab cup
	robot->chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	robot->chassis.moveToPoint(-39.5, -43.5, 1000, {.maxSpeed = 50}, false);
	pros::delay(100);
	robot->toggleClaw();
	pros::delay(200);
	robot->chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	robot->cascade.move_absolute(1200, 600);
	pros::delay(600);
	// drop cup
	robot->chassis.turnToPoint(-24,-37,1000,{.maxSpeed = 100}, false);
	pros::delay(100);
	robot->chassis.moveToPoint(-16, -37, 800,{.maxSpeed = 50}, false);
	pros::delay(100);
	robot->cascade.move_absolute(-100, 300);
	pros::delay(700);
	robot->toggleClaw();
	pros::delay(400);
	// toggle
	robot->chassis.moveToPoint(-45, -43, 2000, {.forwards = false, .maxSpeed = 100}, false);
	robot->chassis.turnToPoint(0, 10, 750, {.maxSpeed = 100}, false);
	robot->chassis.moveToPoint(-5, -16, 1000, {.maxSpeed = 100}, false);
	robot->chassis.turnToHeading(0, 500, {.maxSpeed = 100},  false);
	robot->leftMotors.move(-60);
	robot->rightMotors.move(-60);
	pros::delay(1450);
	robot->leftMotors.move(600);
	robot->rightMotors.move(600);
	pros::delay(200);
	robot->leftMotors.move(-70);
	robot->rightMotors.move(-70);
	pros::delay(500);
	robot->leftMotors.move(60);
	robot->rightMotors.move(60);
	pros::delay(300);
	robot->leftMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	robot->rightMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	robot->leftMotors.move(0);
	robot->rightMotors.move(0);
	robot->leftMotors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	robot->rightMotors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	robot->chassis.moveToPoint(0, 0, 2000, {.maxSpeed = 100}, false);
}
void Autons::blueRight() {

}
void Autons::blueLeft() {

}
void Autons::skills() {

}