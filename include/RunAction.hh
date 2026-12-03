//
// Created by ilker on 10/22/25.
//

#ifndef GDMLOPTICKS_RUNACTION_HH
#define GDMLOPTICKS_RUNACTION_HH

#include "G4UserRunAction.hh"
#include "chrono"
#include "vector"
#include "G4GenericMessenger.hh"


class RunAction:public G4UserRunAction
{
public:
  //Construct
  RunAction();
  // Destruct
  ~RunAction();
  void BeginOfRunAction(const G4Run*) override;
  void EndOfRunAction(const G4Run*) override;
  std::vector<double> RunTimes;
  std::vector<double> NPhotons;
  double RunTime;
  std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
  G4GenericMessenger* fmsg;
  G4String fFileName;

};


#endif //GDMLOPTICKS_RUNACTION_HH