#ifndef SAGITTACORRECTION_H
#define SAGITTACORRECTION_H

#include <TFile.h>
#include <TH1.h>
#include <TH2.h>

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "HistUtils.h"
#include "TMath.h"
#include "TString.h"

class SagittaCorrection {

   public:
    // variations
    enum VariationType {
        Nominal,
        statUp,
        statDown,
        OffsetUp,
        OffsetDown,
        None
    };
    static VariationType toEnum(std::string mode);
    static std::string toString(SagittaCorrection::VariationType var);

    SagittaCorrection();
    virtual ~SagittaCorrection();

    void initialize(TString File, std::string histo_name_Sagitta,
                    std::string histo_name_uncOffset,
                    std::string CalibrationType, bool applyOnData = true);
    void finalize();

    double getSagittaBias(float eta, float phi, int step = 0,
                          bool forsyst = false);
    float getSagittaCorrection(float pt, float eta, float phi, float charge,
                               bool isMC = false, VariationType var = Nominal,
                               int binsyst = -1);
    void applySagittaCorrection(std::vector<float>* mu_pt,
                                std::vector<float>* mu_eta,
                                std::vector<float>* mu_phi,
                                std::vector<float>* mu_charge,
                                std::vector<float>* mu_pt_corr);
    int getDeltaBin(double eta, double phi);
    float applyCorrection(float pt, int charge, float deltaS,
                          float deltaS_L1 = 0., float deltaS_nominal = -9e99);
    bool isReady() const { return m_isReady; }

   private:
    TFile *m_file = NULL, *m_file_L1 = NULL;
    TH1D* m_sagittaBias_L2;
    TH2D* m_sagittaBias;
    TH2D* m_uncOffset;
    bool m_applyOnData;
    TString m_CalibrationStyle;
    bool m_isReady = false;

    // for converting GeV-1 or TeV-1 from the inputs to MeV-1
    float m_convfactor;
};

#endif
