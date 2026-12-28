#ifndef OBSTACLE_AVOIDANCE_H
#define OBSTACLE_AVOIDANCE_H

#include <Arduino.h>

/*
 * ObstacleAvoidance
 * HC-SR04 ultrasonic distance sensing and autonomous obstacle avoidance logic.
 */

void obstacleInit();
long obstacleReadDistanceCm();
void obstacleAvoidanceReset();
void obstacleAvoidanceUpdate();

#endif // OBSTACLE_AVOIDANCE_H
