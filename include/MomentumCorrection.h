#ifndef MOMENTUMCORRECTION_H
#define MOMENTUMCORRECTION_H

#include <TFile.h>
#include <TH1.h>
#include <TH2.h>
#include <TRandom3.h>

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "TMath.h"
#include "TString.h"

class MomentumCorrection {

   public:
    // the calibration factors alpha are either defined as Edata = (1+alpha) *
    // Emc, or Edata = alpha * Emc. Scale corrections are applied accordingly.
    // Resolution corrections  and all systematic variations are always applied
    // on MC
    enum ScaleCorrectionType {
        DataRel,  // Edata -> Edata / (1+alpha)
        DataAbs,  // Edata -> Edata / alpha
        MCRel,    // Emc   -> Emc * (1+alpha)
        MCAbs     // Emc   -> Emc * alpha
    };

    // allow for various resolution corrections.
    enum ResolutionCorrectionType { Calo, Tracker };

    // variations
    enum VariationType {
        Nominal,
        scaleUp,
        scaleDown,
        shiftUp,
        shiftDown,
        aUp,
        aDown,
        bUp,
        bDown,
        cUp,
        cDown,
        s0Up,
        s0Down,
        s1Up,
        s1Down,
        s2Up,
        s2Down,
        None
    };

    static VariationType toEnum(std::string mode);
    static std::string toString(MomentumCorrection::VariationType var);

    MomentumCorrection();
    virtual ~MomentumCorrection();

    void initialize(std::string file, ScaleCorrectionType stype,
                    ResolutionCorrectionType rtype, bool isMC,
                    std::string name = "Wmass", std::string suffix = "");
    void finalize();

    double getScale(double eta, double phi, VariationType var = Nominal,
                    int binsyst = -1, bool step2 = false) const;
    double getShift(double eta, double phi, VariationType var = Nominal,
                    int binsyst = -1) const;
    double getEloss(double eta, bool dosyst = false) const;
    double getScaleCorrection(double pt, double eta, double phi,
                              VariationType var = Nominal,
                              int binsyst = -1) const;

    double getResolution(double pt, double eta, double phi,
                         VariationType var = Nominal, int binsyst = -1,
                         bool step2 = false) const;
    double getErrorScaleCorr(double pt, double eta, VariationType var = Nominal,
                             int binsyst = -1, double ptTrue = -1,
                             double pTrue = -1) const;
    double getResolutionCorrection(double pt, double eta, double phi,
                                   VariationType var = Nominal,
                                   int binsyst = -1, int seed = -1,
                                   double ptTrue = -1, double pTrue = -1);

    double getSystVariationWeight(double pt, double eta, double phi,
                                  VariationType var = Nominal,
                                  int binsyst = -1) const;

    // Versions without phi
    double getScale(double eta, VariationType var = Nominal, int binsyst = -1,
                    bool step2 = false) const {
        return getScale(eta, 0., var, binsyst, step2);
    }
    double getShift(double eta, VariationType var = Nominal,
                    int binsyst = -1) const {
        return getShift(eta, 0., var, binsyst);
    }
    double getScaleCorrection(double pt, double eta,
                              VariationType var = Nominal,
                              int binsyst = -1) const {
        return getScaleCorrection(pt, eta, 0., var, binsyst);
    }
    double getResolution(double pt, double eta, VariationType var = Nominal,
                         int binsyst = -1, bool step2 = false) const {
        return getResolution(pt, eta, 0., var, binsyst, step2);
    }
    double getResolutionCorrection(double pt, double eta,
                                   VariationType var = Nominal,
                                   int binsyst = -1, int seed = -1,
                                   double ptTrue = -1) {
        return getResolutionCorrection(pt, eta, 0., var, binsyst, seed, ptTrue);
    }
    double getSystVariationWeight(double pt, double eta,
                                  VariationType var = Nominal,
                                  int binsyst = -1) const {
        return getSystVariationWeight(pt, eta, 0., var, binsyst);
    }

    void setSeed(int seed) { m_random->SetSeed(seed); }

    int getAlphaNbins() const { return m_alphaNbins; }
    int getShiftNbins() const { return m_shiftNbins; }
    int getACaloNbins() const { return m_aCaloNbins; }
    int getBCaloNbins() const { return m_bCaloNbins; }
    int getCCaloNbins() const { return m_cCaloNbins; }
    int getS0TrkNbins() const { return m_s0TrkNbins; }
    int getS1TrkNbins() const { return m_s1TrkNbins; }
    int getS2TrkNbins() const { return m_s2TrkNbins; }

    int getAlphaBin(double eta, double phi) const;
    int getCCaloBin(double eta, double phi) const;
    int getAlphaBin(double eta) const { return getAlphaBin(eta, 0.); }
    int getCCaloBin(double eta) const { return getCCaloBin(eta, 0.); }

    bool isReady() const { return m_isReady; }

    void setDoStep2(bool dostep2 = true) { m_dostep2 = dostep2; }

   private:
    TFile* m_file = NULL;

    TH2D* m_alpha = NULL;
    TH2D* m_alpha_up = NULL;
    TH2D* m_alpha_down = NULL;
    int m_alphaNbins = -1;
    TH2D* m_shift = NULL;
    int m_shiftNbins = -1;

    TH2D* m_aCalo = NULL;
    int m_aCaloNbins = -1;
    TH2D* m_bCalo = NULL;
    int m_bCaloNbins = -1;
    TH2D* m_cCalo = NULL;
    int m_cCaloNbins = -1;

    TH2D* m_s0Trk = NULL;
    int m_s0TrkNbins = -1;
    TH2D* m_s1Trk = NULL;
    TH2D* m_s1Trk_up = NULL;
    TH2D* m_s1Trk_down = NULL;
    int m_s1TrkNbins = -1;
    TH2D* m_s2Trk = NULL;
    TH2D* m_s2Trk_up = NULL;
    TH2D* m_s2Trk_down = NULL;
    int m_s2TrkNbins = -1;

    // for the matrix method
    TH2D* m_alpha2nd = NULL;
    TH2D* m_alpha2nd_up = NULL;
    TH2D* m_s1Trk2nd = NULL;
    TH2D* m_s2Trk2nd = NULL;
    double m_factor = 1.;

    // for the ErrorScaling method
    TFile* m_file_data_l4 = NULL;
    TFile* m_file_mc_l4 = NULL;
    TH2D* m_eloss_l4 = NULL;
    TH2D* m_eloss_l4_syst = NULL;
    TH2D* m_pCritTrk = NULL;
    int m_pCritTrkNbins = -1;
    TH2D* m_auxSigmaScatTrk = NULL;
    int m_auxSigmaScatTrkNbins = -1;
    bool m_dosyst = false;

    // disable the second step of the correction
    bool m_dostep2 = true;

    std::string m_CalibrationStyle;

    ScaleCorrectionType m_scaleType;
    ResolutionCorrectionType m_resolType;

    TRandom3* m_random = NULL;
    double m_rn;

    bool m_isMC;
    bool m_isReady = false;
};

#endif
