#ifndef WEAKMODECORRECTION_H
#define WEAKMODEOCRRECTION_H

#include <string>

#include "TFile.h"
#include "TH1.h"
#include "TLorentzVector.h"

class WeakModeCorrection {
   public:
    WeakModeCorrection() {}
    ~WeakModeCorrection();

    void initialize(std::string file, std::string tracktype, bool isMC,
                    bool applyOnData);

    TLorentzVector correct(const TLorentzVector &l_uncor);

    bool isReady() const { return m_isReady; }

   private:
    TFile *m_file = NULL;
    TH1D *m_heZ = NULL;
    TH1D *m_heB = NULL;
    TH1D *m_heR = NULL;

    bool m_isMC;
    bool m_applyOnData;
    bool m_isReady = false;
};

#endif  // #ifndef WEAKMODECORRECTION_H