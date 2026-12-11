#include "vex.h"
using namespace vex;
competition Competition;




Drive chassis(

//Pick your drive setup from the list below:
//ZERO_TRACKER_NO_ODOM
//ZERO_TRACKER_ODOM
//TANK_ONE_FORWARD_ENCODER
//TANK_ONE_FORWARD_ROTATION
//TANK_ONE_SIDEWAYS_ENCODER
//TANK_ONE_SIDEWAYS_ROTATION
//TANK_TWO_ENCODER
//TANK_TWO_ROTATION
//HOLONOMIC_TWO_ENCODER
//HOLONOMIC_TWO_ROTATION
//
//Write it here:
ZERO_TRACKER_NO_ODOM,

//Add the names of your Drive motors into the motor groups below, separated by commas, i.e. motor_group(Motor1,Motor2,Motor3).
//You will input whatever motor names you chose when you configured your robot using the sidebar configurer, they don't have to be "Motor1" and "Motor2".

//Left Motors:
motor_group(LeftFront, LeftBack),

//Right Motors:
motor_group(RightFront, RightBack),

//Specify the PORT NUMBER of your inertial sensor, in PORT format (i.e. "PORT1", not simply "1"):
PORT16,

//Input your wheel diameter. (4" omnis are actually closer to 4.125"):
3.25,

//External ratio, must be in decimal, in the format of input teeth/output teeth.
//If your motor has an 84-tooth gear and your wheel has a 60-tooth gear, this value will be 1.4.
//If the motor drives the wheel directly, this value is 1:
0.6,

//Gyro scale, this is what your gyro reads when you spin the robot 360 degrees.
//For most cases 360 will do fine here, but this scale factor can be very helpful when precision is necessary.
600,

/*---------------------------------------------------------------------------*/
/*                                  PAUSE!                                   */
/*                                                                           */
/*  The rest of the drive constructor is for robots using POSITION TRACKING. */
/*  If you are not using position tracking, leave the rest of the values as  */
/*  they are.                                                                */
/*---------------------------------------------------------------------------*/

//If you are using ZERO_TRACKER_ODOM, you ONLY need to adjust the FORWARD TRACKER CENTER DISTANCE.

//FOR HOLONOMIC DRIVES ONLY: Input your drive motors by position. This is only necessary for holonomic drives, otherwise this section can be left alone.
//LF:      //RF:    
PORT19,     -PORT20,

//LB:      //RB: 
PORT10,     -PORT9,

//If you are using position tracking, this is the Forward Tracker port (the tracker which runs parallel to the direction of the chassis).
//If this is a rotation sensor, enter it in "PORT1" format, inputting the port below.
//If this is an encoder, enter the port as an integer. Triport A will be a "1", Triport B will be a "2", etc.
3,

//Input the Forward Tracker diameter (reverse it to make the direction switch):
2.75,

//Input Forward Tracker center distance (a positive distance corresponds to a tracker on the right side of the robot, negative is left.)
//For a zero tracker tank drive with odom, put the positive distance from the center of the robot to the right side of the drive.
//This distance is in inches:
4,

//Input the Sideways Tracker Port, following the same steps as the Forward Tracker Port:
1,

//Sideways tracker diameter (reverse to make the direction switch):
-2.75,

//Sideways tracker center distance (positive distance is behind the center of the robot, negative is in front):
5.5

);

int current_auton_selection = 0;
bool auto_started = false;

/**
 * Function before autonomous. It prints the current auton number on the screen
 * and tapping the screen cycles the selected auton by 1. Add anything else you
 * may need, like resetting pneumatic components. You can rename these autons to
 * be more descriptive, if you like.
 */

void pre_auton() {
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  default_constants();
  Inertial1.calibrate();
  wait(2000, msec); // Wait for 2 seconds to allow the inertial sensor to calibrate
  while(!auto_started){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5, 20, "JAR Template v1.2.0");
    Brain.Screen.printAt(5, 40, "Battery Percentage:");
    Brain.Screen.printAt(5, 60, "%d", Brain.Battery.capacity());
    Brain.Screen.printAt(5, 80, "Chassis Heading Reading:");
    Brain.Screen.printAt(5, 100, "%f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5, 120, "Selected Auton:");
    switch(current_auton_selection){
      case 0:
        Brain.Screen.printAt(5, 140, "My First Auton");
        break;
      case 1:
        Brain.Screen.printAt(5, 140, "Auton 2");
        break;
      case 2:
        Brain.Screen.printAt(5, 140, "Auton 3");
        break;
      case 3:
        Brain.Screen.printAt(5, 140, "Auton 4");
        break;
      case 4:
        Brain.Screen.printAt(5, 140, "Auton 5");
        break;
      case 5:
        Brain.Screen.printAt(5, 140, "Auton 6");
        break;
      case 6:
        Brain.Screen.printAt(5, 140, "Auton 7");
        break;
      case 7:
        Brain.Screen.printAt(5, 140, "Auton 8");
        break;
    }
    if(Brain.Screen.pressing()){
      while(Brain.Screen.pressing()) {}
      current_auton_selection ++;
    } else if (current_auton_selection == 8){
      current_auton_selection = 0;
    }
    task::sleep(10);
  }
}

/**
 * Auton function, which runs the selected auton. Case 0 is the default,
 * and will run in the brain screen goes untouched during preauton. Replace
 * drive_test(), for example, with your own auton function you created in
 * autons.cpp and declared in autons.h.
 */

void autonomous(void) {
  auto_started = true;
  switch(current_auton_selection){ 
    case 0:
      match_auton();
      break;
    case 1:         
      drive_test();
      break;
    case 2:
      turn_test();
      break;
    case 3:
      swing_test();
      break;
    case 4:
      full_test();
      break;
    case 5:
      odom_test();
      break;
    case 6:
      tank_odom_test();
      break;
    case 7:
      holonomic_odom_test();
      break;
 }
}

void MoveElevator(int position){
  if(position == 1){
    LElevate1.spin(fwd, 6, volt);
    LElevate2.spin(fwd, 6, volt);
    RElevate1.spin(fwd, 6, volt);
    RElevate2.spin(fwd, 6, volt);
    wait(100, msec); //position the elevator
    LElevate1.stop();
    LElevate2.stop();
     RElevate1.stop();
    RElevate2.stop();
  }
  else if(position == 2){
    LElevate1.spin(fwd, 6, volt);
    LElevate2.spin(fwd, 6, volt);
    RElevate1.spin(fwd, 6, volt);
    RElevate2.spin(fwd, 6, volt);
    wait(200, msec); //position the elevator
    LElevate1.stop();
    LElevate2.stop();
    RElevate1.stop();
    RElevate2.stop();
  }
  else if(position == 3){
   LElevate1.spin(fwd, 6, volt);
    LElevate2.spin(fwd, 6, volt);
    RElevate1.spin(fwd, 6, volt);
    RElevate2.spin(fwd, 6, volt);
    wait(300, msec); //position the elevator
    LElevate1.stop();
    LElevate2.stop();
    RElevate1.stop();
    RElevate2.stop();
  }
 /* else if(position == 4){
    LElevate1.spin(fwd, 6, volt);
    LElevate2.spin(fwd, 6, volt);
    RElevate1.spin(fwd, 6, volt);
    RElevate2.spin(fwd, 6, volt);
    wait(400, msec); //position the elevator
    Elevate1.stop();
    Elevate2.stop();
  }*/

}
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void usercontrol(void) {
  // User control code here, inside the loop
  int Spin = 0;
  int Spin2 = 0;


  LElevate1.setPosition(0, degrees);
  LElevate2.setPosition(0, degrees);
  RElevate1.setPosition(0, degrees);
  RElevate2.setPosition(0, degrees);

  while (1) {
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.
Brain.Screen.printAt(10, 60, "Elevator Position: %f", LElevate1.position(degrees));
    // ........................................................................
    // Insert user code here. This is where you use the joystick values to
    // update your motors, etc.

    if(Controller1.ButtonR1.pressing()){
      LElevate1.spin(fwd, 6, volt);
      LElevate2.spin(fwd, 6, volt);
      RElevate1.spin(fwd, 6, volt);
      RElevate2.spin(fwd, 6, volt);
    } 
    else if(Controller1.ButtonR2.pressing() && LElevate1.position(degrees) > 0){ 
      LElevate1.spin(reverse, 6, volt);  // elevators
      LElevate2.spin(reverse, 6, volt);
      RElevate1.spin(reverse, 6, volt);
      RElevate2.spin(reverse, 6, volt);
    }
    else{

      if(LElevate1.position(degrees) > 300){
      LElevate1.stop(hold);
      LElevate2.stop(hold);
      RElevate1.stop(hold);
      RElevate2.stop(hold);
      }
      else{
      LElevate1.stop();
      LElevate2.stop();
      RElevate1.stop();
      RElevate2.stop();
      }
      
    
    }
  if(Controller1.ButtonL1.pressing()){
      Claw1.spin(fwd, 6, volt);            // claws open & close
    } 
    else if(Controller1.ButtonL2.pressing()){ 
      Claw1.spin(reverse, 6, volt);
    }

    if(Controller1.ButtonDown.pressing() && Spin == 0){
      ClawSmallSpin.spin(fwd, 6, volt);     
      Spin = 1;        // claws small
    } 
    else if(Controller1.ButtonDown.pressing() && Spin == 1){ 
      ClawSmallSpin.spin(reverse, 6, volt);
      Spin = 0;
    }

    if(Controller1.ButtonB.pressing() && Spin2 == 0){
      ClawBigSpin.spin(fwd, 6, volt);
      Spin2 = 1;                      // claws big
    } 
    else if(Controller1.ButtonB.pressing() && Spin2 == 1){ 
      ClawBigSpin.spin(reverse, 6, volt);
      Spin2 = 0;
    }
    // ........................................................................

    //Replace this line with chassis.control_tank(); for tank drive 
    //or chassis.control_holonomic(); for holo drive.
    //chassis.control_holonomic();
    chassis.control_arcade();

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
   Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
   
  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
    
  }
}
