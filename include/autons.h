#ifndef AUTONS_H
#define AUTONS_H

#include "robot.h"

class Autons {
    public:
        // pointers
        Autons(std::shared_ptr<Robot> robot);
        void redRight();
        void redLeft();
        void blueRight();
        void blueLeft();
        void skills();
    private:
        std::shared_ptr<Robot> robot;
};
#endif // AUTONS_H