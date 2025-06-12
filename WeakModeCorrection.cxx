#include "include/WeakModeCorrection.h"

#include <iostream>

using namespace std;

WeakModeCorrection::~WeakModeCorrection() {
    if (m_file && m_file->IsOpen())
        m_file->Close();
}

void WeakModeCorrection::initialize(std::string file, std::string tracktype,
                                    bool isMC, bool applyOnData) {
    m_isMC = isMC;
    m_applyOnData = applyOnData;

    m_file = TFile::Open(file.c_str());
    if (m_file && m_file->IsOpen()) {
        m_heZ = (TH1D *)m_file->Get(("hepsZ_" + tracktype).c_str());
        m_heB = (TH1D *)m_file->Get(("hepsB_" + tracktype).c_str());
        m_heR = (TH1D *)m_file->Get(("hepsR_" + tracktype).c_str());

        cout << "WeakModeCorrection: initialised! file = " << file
             << " tracktype = " << tracktype << endl;

        m_isReady = m_heZ && m_heB && m_heR;
    } else {
        m_isReady = false;
        m_file = NULL;
        cout << "FAILED to initialise WeakModeCorrection!" << endl;
    }
}

TLorentzVector WeakModeCorrection::correct(const TLorentzVector &l_uncor) {
    // This function applies the correction in all components of the momentum
    // it takes the lepton and return a corrected lepton

    // do we need to do anything at all?
    if ((m_isMC && m_applyOnData) || (!m_isMC && !m_applyOnData))
        return l_uncor;

    // protection in case of empty histos
    if (!m_heZ || !m_heB || !m_heR)
        return l_uncor;

    // We get the quantities of the lepton
    double Px = l_uncor.Px();
    double Py = l_uncor.Py();
    double Pz = l_uncor.Pz();
    double lm = l_uncor.M();
    double etal = l_uncor.Eta();

    // the sign of the correction depends on whether we correct data or MC
    double pm = m_applyOnData ? -1. : 1.;

    // find the eta of the muon and get the correction
    // NB: corrections are derived in J/psi rapidity
    int ybin = m_heR->GetXaxis()->FindBin(etal);
    double eZ = pm * m_heZ->GetBinContent(ybin);
    double eB = pm * m_heB->GetBinContent(ybin);
    double eR = pm * m_heR->GetBinContent(ybin);

    // apply the correction to each component
    double PxC = (1. + eR) * (1. + eB) * Px;
    double PyC = (1. + eR) * (1. + eB) * Py;
    double PzC = (1. + eB) * (1. + eZ) * Pz;
    double Ec = sqrt(PxC * PxC + PyC * PyC + PzC * PzC + lm * lm);
    // Create a new lepton
    return TLorentzVector(PxC, PyC, PzC, Ec);
}
