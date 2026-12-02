#ifndef INTERFACE_H
#define INTERFACE_H

namespace interface {

enum class Auton { NONE, RED_LEFT, RED_RIGHT, BLUE_LEFT, BLUE_RIGHT, SKILLS };

// start the interface
void init();

// auton selected
Auton selected();

// debug lines
void print(int line, const char* format, ...);

} // namespace interface

#endif // INTERFACE_H
