#include "main.h"
#include <memory>
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motors.h"
#include "robot.h"
#include "interface.h"
#include "autons.h"

// pointers
std::shared_ptr<Robot> robot = std::make_shared<Robot>();
Autons autons(robot);

int cascadeTimer=61, repeatFix[3]={0,0,0};

// controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

void initialize() {
	robot->toggleClaw();
    pros::lcd::initialize();
	interface::init();
    robot->chassis.calibrate();
	robot->cascade.set_zero_position(0);
	interface::print(0, "> ready to go");
}

void disabled() {}

void competition_initialize() {}

// get a path used for pure pursuit
// this needs to be put outside a function
ASSET(example_txt);

void autonomous() {
	switch (interface::selected()) {
		case interface::Auton::RED_LEFT:
			autons.redLeft();
			break;
		case interface::Auton::RED_RIGHT:
			autons.redRight();
			break;
		case interface::Auton::BLUE_LEFT:
			autons.blueLeft();
			break;
		case interface::Auton::BLUE_RIGHT:
			autons.blueRight();
			break;
		case interface::Auton::SKILLS:
			autons.skills();
			break;
		default:
			break;
	}
}	

void opcontrol() {
    while (true) {
		// timer increments
		cascadeTimer++;
		repeatFix[0]++;
		repeatFix[1]++;
		repeatFix[2]++;

        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        robot->chassis.arcade(leftY, rightX);
		robot->cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

		lemlib::Pose pose = robot->chassis.getPose();
		interface::print(0, "> x: %.1f, y: %.1f", pose.x, pose.y);
		interface::print(1, "> imu heading: %.1f", pose.theta);
		interface::print(2, "> cascade: %d", robot->cascade.get_position());

        pros::delay(20);

		if (controller.get_digital(DIGITAL_R1)) {
      		robot->cascade.move_velocity(600);
    	}
   		else if (controller.get_digital(DIGITAL_R2)) {
      		robot->cascade.move_velocity(-600); 
    	}
		else if (controller.get_digital(DIGITAL_A)) {
			if (repeatFix[0] > 20) {
				robot->toggleClaw();
				repeatFix[0]=0;
			}
    	}
		else if (controller.get_digital(DIGITAL_L1)) {
			robot->cascade.move_absolute(0, -600);
			cascadeTimer=0;
		}
		else {
			
			if (cascadeTimer > 60) {
			robot->cascade.move_velocity(0);
			}
		}

    }
}
