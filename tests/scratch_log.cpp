#include "simlog.h"
#include <fstream>
#include <iostream>
using namespace std;

int main()
{
    SimLog log;

    log.setStep(0);
    log.requestReported(1, 17, "MEDICAL", 1);
    log.requestReported(2, 31, "SEARCH", 5);

    log.setStep(20);  log.eventBlock(22, true);
    log.setStep(35);  log.eventBlock(3, true);
    log.requestAssigned(12, 3);
    log.robotState(3, RS_AVAILABLE, RS_TRAVELLING);

    log.setStep(36);  log.robotMove(3, 4, 7, 82);
    log.robotReroute(3, 14);

    log.setStep(40);  log.requestCompleted(12);
    log.setStep(41);  log.requestFailed(20, FR_NO_CAPABLE_ROBOT);
    log.setStep(45);  log.eventStation(19, false);
    log.setStep(60);  log.eventBlock(11, false);
    log.setStep(75);  log.eventUrgency(21, 5);
    log.setStep(80);  log.eventRobotOnline(2, false);
    log.requestReleased(30, 2);
    log.setStep(100); log.eventStation(19, true);
    log.setStep(120); log.eventRobotOnline(2, true);
    log.flush();

    // prove the stream switch works
    ofstream f("tests/log_test.txt");
    log.setStream(f);
    log.setStep(250);
    log.requestCompleted(99);
    f.close();

    return 0;
}