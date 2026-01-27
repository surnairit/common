#ifndef MOMENTUMCORRECTION_CXX
#define MOMENTUMCORRECTION_CXX

#include "include/MomentumCorrection.h"

#include "include/HistUtils.h"

using namespace HistUtils;
using namespace std;

MomentumCorrection::MomentumCorrection() {}

MomentumCorrection::~MomentumCorrection() {
    if (m_random)
        delete m_random;
    if (m_file && m_file->IsOpen())
        m_file->Close();
    if (m_file_data_l4 && m_file_data_l4->IsOpen())
        m_file_data_l4->Close();
    if (m_file_mc_l4 && m_file_mc_l4->IsOpen())
        m_file_mc_l4->Close();
}

void MomentumCorrection::initialize(string file, ScaleCorrectionType stype,
                                    ResolutionCorrectionType rtype, bool isMC,
                                    string CalibrationStyle, string suffix) {

    m_random = new TRandom3();
    m_scaleType = stype;
    m_resolType = rtype;
    m_isMC = isMC;

    cout << endl << "Initializing MomentumCorrection" << endl;

    m_file = TFile::Open(file.c_str());
    if (m_file == NULL) {
        cout << "Calibration file " << file << " not found!" << endl;
        exit(10);
    }
    m_CalibrationStyle = CalibrationStyle;
    if (CalibrationStyle == "Wmass") {
        m_alpha = Convert1DTo2D(m_file, "alpha", suffix);
        m_shift = Convert1DTo2D(m_file, "shift", suffix);
        m_aCalo = Convert1DTo2D(m_file, "aCalo", suffix);
        m_bCalo = Convert1DTo2D(m_file, "bCalo", suffix);
        m_cCalo = Convert1DTo2D(m_file, "cCalo", suffix);
        m_s0Trk = Convert1DTo2D(m_file, "s0Trk", suffix);
        m_s1Trk = Convert1DTo2D(m_file, "s1Trk", suffix);
        m_s2Trk = Convert1DTo2D(m_file, "s2Trk", suffix);
    } else if (CalibrationStyle.starts_with("MCP")) {
        m_alpha = HistUtils::GetFromTFile<TH2D>(m_file, "alpha", suffix);
        m_shift = HistUtils::GetFromTFile<TH2D>(m_file, "shift", suffix);
        m_s0Trk = HistUtils::GetFromTFile<TH2D>(m_file, "s0Trk", suffix);
        m_s1Trk = HistUtils::GetFromTFile<TH2D>(m_file, "s1Trk", suffix);
        m_s2Trk = HistUtils::GetFromTFile<TH2D>(m_file, "s2Trk", suffix);
        m_alpha2nd =
            HistUtils::GetFromTFile<TH2D>(m_file, "alpha_lvl2", suffix);
        m_s1Trk2nd =
            HistUtils::GetFromTFile<TH2D>(m_file, "s1Trk_lvl2", suffix);
        m_s2Trk2nd =
            HistUtils::GetFromTFile<TH2D>(m_file, "s2Trk_lvl2", suffix);
    } else if (CalibrationStyle == "ErrorScaling") {
        // we have specific member variables for ErrorScaling
        TString file_data_l4 = TString(file.c_str());
        file_data_l4.ReplaceAll("_L3_", "_L4_")
            .ReplaceAll("_L4_Phi_", "_L4_SimFit_");
        TString file_mc_l4 = file_data_l4;
        file_mc_l4.ReplaceAll("_Data", "_MC");
        m_file_data_l4 = TFile::Open(file_data_l4);
        m_file_mc_l4 = TFile::Open(file_mc_l4);
        if (m_file_data_l4 == NULL) {
            cout << "Calibration file " << file_data_l4
                 << " not found! Using instead " << file << endl;
            m_file_data_l4 = TFile::Open(file.c_str());
        }
        if (m_file_mc_l4 == NULL) {
            cout << "Calibration file " << file_mc_l4
                 << " not found! Using instead " << file_data_l4 << endl;
            m_file_mc_l4 = TFile::Open(file_data_l4);
        }

        // read the histos
        // nominal scale parameters
        m_alpha = Convert1DTo2D(m_file, "SCALEBIAS");
        m_alpha2nd = Convert1DTo2D(m_file_data_l4, "SCALEBIAS");
        m_eloss_l4 = Convert1DTo2D(m_file_data_l4, "MATLOSS");
        // scale parameters for syst
        m_alpha_up = Convert1DTo2D(m_file, "SCALEBIAS", suffix);
        m_alpha2nd_up = Convert1DTo2D(m_file_data_l4, "SCALEBIAS", suffix);
        m_eloss_l4_syst = Convert1DTo2D(m_file_data_l4, "MATLOSS", suffix);
        // resolution parameters
        m_s1Trk = Convert1DTo2D(m_file_mc_l4, "RESSCALESCAT", suffix);
        m_s2Trk = Convert1DTo2D(m_file_mc_l4, "RESSCALEINTRINSIC", suffix);
        m_pCritTrk = Convert1DTo2D(m_file_mc_l4, "RESSCALEMCTERM", suffix);
        m_auxSigmaScatTrk =
            Convert1DTo2D(m_file_mc_l4, "RESSCALEMCSIGMASCAT", suffix);
    } else if (CalibrationStyle == "Matrix") {
        m_alpha = Convert1DTo2D(m_file, "scale", suffix);
        m_s1Trk = Convert1DTo2D(m_file, "resolution", suffix);
        m_alpha2nd = Convert1DTo2D(m_file, "scale2nd", suffix);
        m_s1Trk2nd = Convert1DTo2D(m_file, "resolution2nd", suffix);
        TH1D *hfactor = (TH1D *)m_file->Get("factor");
        if (hfactor)
            m_factor = hfactor->GetBinContent(1);
    }

    if (m_alpha && !m_alpha_up) {
        m_alphaNbins = m_alpha->GetNbinsX();
        m_alpha_up = (TH2D *)m_file->Get("alpha_up");
        m_alpha_down = (TH2D *)m_file->Get("alpha_down");
    }
    if (m_shift)
        m_shiftNbins = m_shift->GetNbinsX();
    if (m_aCalo)
        m_aCaloNbins = m_aCalo->GetNbinsX();
    if (m_bCalo)
        m_bCaloNbins = m_bCalo->GetNbinsX();
    if (m_cCalo)
        m_cCaloNbins = m_cCalo->GetNbinsX();
    if (m_s0Trk)
        m_s0TrkNbins = m_s0Trk->GetNbinsX();
    if (m_s1Trk) {
        m_s1TrkNbins = m_s1Trk->GetNbinsX();
        m_s1Trk_up = (TH2D *)m_file->Get("s1Trk_up");
        m_s1Trk_down = (TH2D *)m_file->Get("s1Trk_down");
    }
    if (m_s2Trk) {
        m_s2TrkNbins = m_s2Trk->GetNbinsX();
        m_s2Trk_up = (TH2D *)m_file->Get("s2Trk_up");
        m_s2Trk_down = (TH2D *)m_file->Get("s2Trk_down");
    }
    if (m_pCritTrk) {
        m_pCritTrkNbins = m_pCritTrk->GetNbinsX();
    }

    if (CalibrationStyle != "Wmass" && CalibrationStyle != "MCP" &&
        CalibrationStyle != "MCP_eta" && CalibrationStyle != "MCP_etaphi" &&
        CalibrationStyle != "ErrorScaling" && CalibrationStyle != "Matrix") {
        cout << "Momentum Correction :: Calibration Style --> "
             << CalibrationStyle
             << " is not correctly set up, the options are 'MCP' or "
                "'Wmass' or 'ErrorScaling' or 'Matrix'"
             << endl;
        // exit(10);
    } else {
        // we probably need at least alpha and one of the two resolutions
        m_isReady = m_alpha && (m_s1Trk || m_s2Trk);
    }

    // if the suffix is not "", assume this is for syst (at least for
    // ErrorScaling)
    m_dosyst = (suffix != "");

    // sanity check for ErrorScaling
    if (CalibrationStyle == "ErrorScaling") {
        if (!m_dosyst && stype != DataRel) {
            cout << "ERROR MomentumCalibration is not configured properly."
                 << endl;
            cout << "For ErrorScaling without suffix (nominal), the "
                    "ScaleCorrectionType should be DataRel, not "
                 << stype << endl;
            exit(10);
        }
        if (m_dosyst && stype != MCRel) {
            cout << "ERROR MomentumCalibration is not configured properly."
                 << endl;
            cout << "For ErrorScaling with suffix=" << suffix
                 << " (syst), the ScaleCorrectionType should be MCRel, not "
                 << stype << endl;
            exit(10);
        }
    }

    cout << " - from file : " << file << endl;
    if (m_file_data_l4)
        cout << "   (data L4  : " << m_file_data_l4->GetName() << ")" << endl;
    if (m_file_mc_l4)
        cout << "   (mc L4  : " << m_file_mc_l4->GetName() << ")" << endl;
    cout << " - found histograms : " << endl;
    cout << "     alpha : " << m_alpha << endl;
    cout << "     alpha (up) : " << m_alpha_up << endl;
    cout << "     alpha (down) : " << m_alpha_down << endl;
    cout << "     alpha_lvl2 : " << m_alpha2nd << endl;
    cout << "     alpha_lvl2 (up) : " << m_alpha2nd_up << endl;
    cout << "     eloss : " << m_eloss_l4 << endl;
    cout << "     eloss (syst) : " << m_eloss_l4_syst << endl;
    cout << "     shift : " << m_shift << endl;
    cout << "     aCalo : " << m_aCalo << endl;
    cout << "     bCalo : " << m_bCalo << endl;
    cout << "     cCalo : " << m_cCalo << endl;
    cout << "     s0Trk : " << m_s0Trk << endl;
    cout << "     s1Trk : " << m_s1Trk << endl;
    cout << "     s2Trk : " << m_s2Trk << endl;
    cout << "     s1Trk_lvl2 : " << m_s1Trk2nd << endl;
    cout << "     s2Trk_lvl2 : " << m_s2Trk2nd << endl;
    cout << "     pCritTrk : " << m_pCritTrk << endl;
    cout << " - calibration style : " << CalibrationStyle << endl;
    cout << " - scale type : " << m_scaleType << endl;
    cout << " - resolution type : " << m_resolType << endl;
    cout << " - MC/Data (1/0)   : " << m_isMC << endl;
    cout << " - suffix : " << suffix << endl;
    cout << " - Ready? (1/0) " << m_isReady << endl;

    return;
}

void MomentumCorrection::finalize() {
    if (m_file && m_file->IsOpen())
        m_file->Close();
    return;
}

double MomentumCorrection::getScale(double eta, double phi, VariationType var,
                                    int binsyst, bool step2) const {

    // set default and exit if there nothing to do
    double scale = 1.;

    // for the matrix correction, there are two steps
    auto halpha = step2 ? m_alpha2nd : m_alpha;
    auto halpha_up = step2 ? m_alpha2nd_up : m_alpha_up;
    auto halpha_down = step2 ? m_alpha2nd_up : m_alpha_down;

    if (!halpha || var == None)
        return scale;

    int bin = halpha->FindBin(eta, phi);

    // cout << " eta--> " << eta << "   " << " phi-->"  << phi << "  "  <<
    // bin <<  " / " << endl;

    // correction defined as Edata = (1+alpha)*Emc; applied to data; systematics
    // on MC
    if (m_scaleType == DataRel) {

        if (!m_isMC)  // data
            scale = 1. + halpha->GetBinContent(bin);
        else {  // MC
            scale = 1.;
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp)
                    scale += halpha->GetBinError(bin);
                else if (var == scaleDown)
                    scale -= halpha->GetBinError(bin);
            }
        }

        // correction defined as Edata = alpha*Emc; applied to data; systematics
        // on MC
    } else if (m_scaleType == DataAbs) {

        if (!m_isMC)  // data
            scale = halpha->GetBinContent(bin);
        else {  // MC
            scale = 1.;
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp)
                    scale += halpha->GetBinError(bin);
                else if (var == scaleDown)
                    scale -= halpha->GetBinError(bin);
            }
        }

        // correction defined as Edata = (1+alpha)*Emc; everything applied on MC
    } else if (m_scaleType == MCRel && (m_CalibrationStyle.starts_with("MCP") ||
                                        m_CalibrationStyle == "ErrorScaling" ||
                                        m_CalibrationStyle == "Matrix")) {

        if (!m_isMC)  // data
            scale = 1.;
        else {  // MC
            scale = 1. + halpha->GetBinContent(bin);
            // ignore binsyst for ErrorScaling
            if (var > Nominal && ((binsyst > 0 && bin == binsyst) ||
                                  m_CalibrationStyle == "ErrorScaling")) {
                if (var == scaleUp) {
                    scale = 1 + halpha_up->GetBinContent(bin);
                } else if (var == scaleDown) {
                    scale = 1 + halpha_down->GetBinContent(bin);
                }
            }
        }
    } else if (m_scaleType == MCRel && m_CalibrationStyle == "Wmass") {

        if (!m_isMC)  // data
            scale = 1.;
        else {  // MC
            scale = 1. + halpha->GetBinContent(bin);
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp)
                    scale += halpha->GetBinError(bin);
                else if (var == scaleDown)
                    scale -= halpha->GetBinError(bin);
            }
        }
        // correction defined as Edata = alpha*Emc; everything applied on MC
    } else if (m_scaleType == MCAbs && m_CalibrationStyle == "Wmass") {

        if (!m_isMC)  // data
            scale = 1.;
        else {  // MC
            scale = halpha->GetBinContent(bin);
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp)
                    scale += halpha->GetBinError(bin);
                else if (var == scaleDown)
                    scale -= halpha->GetBinError(bin);
            }
        }
    }

    return scale;
}

double MomentumCorrection::getShift(double eta, double phi, VariationType var,
                                    int binsyst) const {

    // set default and exit if there nothing to do
    double shift = 0.;
    if (!m_shift || var == None)
        return shift;

    // get value
    int bin = m_shift->FindBin(eta, phi);
    shift = m_shift->GetBinContent(bin);

    if (var == Nominal)
        return shift;

    // systematic variation if requested
    if (m_isMC && binsyst > 0 && bin == binsyst) {

        if (var == shiftUp)
            shift += m_shift->GetBinError(bin);
        else if (var == shiftDown)
            shift -= m_shift->GetBinError(bin);
    }

    return shift;
}

double MomentumCorrection::getEloss(double eta, bool dosyst) const {
    TH2D *h_eloss = dosyst ? m_eloss_l4_syst : m_eloss_l4;
    if (!h_eloss)
        return 0.;

    // get value (convert from GeV to MeV!!)
    int bin = h_eloss->FindBin(eta, 0);
    return h_eloss->GetBinContent(bin) * 1e3;
}

// conventions : Edata = shift + scale * Emc
// - correction on Data : E --> (E - shift) / scale
// - correction on MC   : E --> shift + scale * Emc

double MomentumCorrection::getScaleCorrection(double pt, double eta, double phi,
                                              VariationType var,
                                              int binsyst) const {

    double ptcorr = pt;
    if ((var == None || var == Nominal) && !m_dosyst &&
        ((m_isMC && (m_scaleType == ScaleCorrectionType::DataRel ||
                     m_scaleType == ScaleCorrectionType::DataAbs)) ||
         (!m_isMC && (m_scaleType == ScaleCorrectionType::MCRel ||
                      m_scaleType == ScaleCorrectionType::MCAbs))))
        return ptcorr;

    // in case resolution is available: the scale correction will go together
    // with the resolution
    if (m_CalibrationStyle == "Matrix" && m_s1Trk)
        return ptcorr;

    double scale = getScale(eta, phi, var, binsyst);
    if (m_CalibrationStyle ==
        "ErrorScaling") {  // the L3 scale is as a function of phi, and the syst
                           // is handled using suffix
        scale = getScale(phi, eta, m_dosyst ? scaleUp : Nominal);
    }
    double shift = getShift(eta, phi, var, binsyst);
    double scale2 = 0;
    double eloss = 0;
    if (m_CalibrationStyle == "MCP_etaphi" ||
        m_CalibrationStyle == "ErrorScaling") {
        scale2 =
            getScale(eta, phi, m_dosyst ? scaleUp : Nominal, -1,
                     true);  // scale as a function of eta, to be applied
                             // as on top of the L3 scale as function of phi
        eloss = getEloss(eta, m_dosyst);
    }

    if (m_CalibrationStyle == "Wmass") {
        if (m_scaleType == DataRel || DataAbs) {
            ptcorr = (pt - shift) / scale;
        } else if (m_scaleType == MCRel || m_scaleType == MCAbs) {
            ptcorr = shift + pt * scale;
        }
    } else if (m_CalibrationStyle == "ErrorScaling") {
        if (!m_dosyst) {  // nominal: apply nominal correction on data
            // L3
            ptcorr = pt * scale;
            // L4
            if (m_dostep2)
                ptcorr = ptcorr * scale2;
            // Eloss (applies on p instead of pt!!)
            ptcorr += eloss / cosh(eta);
        } else {  // syst
            // we are working with MC
            // get the nominal correction
            double scale_nom = getScale(eta, phi, Nominal, -1, false);
            double scale2_nom = getScale(eta, phi, Nominal, -1, true);
            double eloss_nom = getEloss(eta, false);

            // apply the nominal correction
            ptcorr = pt * scale_nom * scale2_nom + eloss_nom / cosh(eta);

            // undo the syst correction
            ptcorr = (ptcorr - eloss / cosh(eta)) / (scale * scale2);
        }
    } else {
        ptcorr = pt * scale;
    }
    if (m_CalibrationStyle == "MCP_etaphi" && m_dostep2) {
        ptcorr = ptcorr * scale2;
    }
    return ptcorr;
}

// the returned resolution is always a smearing correction applied to the MC
// - Calo : sigma/E = a/sqrt(E) ++ b/E ++ c
// - Tracker : sigma/pT = s0/pT ++ s1 ++ s2*pT

double MomentumCorrection::getResolution(double pt, double eta, double phi,
                                         VariationType var, int binsyst,
                                         bool step2) const {

    double sigma2 = 0.;

    if (m_resolType == Calo) {

        double a = -9999.;
        if (m_aCalo) {
            int bin = m_aCalo->FindBin(eta, phi);
            a = m_aCalo->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == aUp)
                    a += m_aCalo->GetBinError(bin);
                else if (var == aDown)
                    a -= m_aCalo->GetBinError(bin);
            }
        }

        double b = -9999.;
        if (m_bCalo) {
            int bin = m_bCalo->FindBin(eta, phi);
            b = m_bCalo->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == bUp)
                    b += m_bCalo->GetBinError(bin);
                else if (var == bDown)
                    b -= m_bCalo->GetBinError(bin);
            }
        }

        double c = -9999.;
        if (m_cCalo) {
            int bin = m_cCalo->FindBin(eta, phi);
            c = m_cCalo->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == cUp)
                    c += m_cCalo->GetBinError(bin);
                else if (var == cDown)
                    c -= m_cCalo->GetBinError(bin);
            }
        }

        if (a > 0)
            sigma2 += pow(a, 2) / (pt * cosh(eta));
        if (b > 0)
            sigma2 += pow(b / (pt * cosh(eta)), 2);
        if (c > 0)
            sigma2 += pow(c, 2);

    } else if (m_resolType == Tracker) {
        // s1 has 2 steps for the matrix method
        auto hs1Trk = step2 ? m_s1Trk2nd : m_s1Trk;

        double s0 = -9999.;
        double s1 = -9999.;
        double s2 = -9999.;
        if (m_s0Trk) {
            int bin = m_s0Trk->FindBin(eta, phi);
            s0 = m_s0Trk->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == s0Up)
                    s0 += m_s0Trk->GetBinError(bin);
                else if (var == s0Down)
                    s0 -= m_s0Trk->GetBinError(bin);
            }
        }
        if (m_CalibrationStyle.starts_with("MCP")) {
            if (hs1Trk) {
                int bin = hs1Trk->FindBin(eta, phi);
                s1 = hs1Trk->GetBinContent(bin);
                if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                    if (var == s1Up)
                        s1 = m_s1Trk_up->GetBinContent(bin);
                    else if (var == s1Down)
                        s1 = m_s1Trk_down->GetBinContent(bin);
                }
            }

            if (m_s2Trk) {
                int bin = m_s2Trk->FindBin(eta, phi);
                s2 = m_s2Trk->GetBinContent(bin);
                if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                    if (var == s2Up)
                        s2 = m_s2Trk_up->GetBinContent(bin);
                    else if (var == s2Down)
                        s2 = m_s2Trk_down->GetBinContent(bin);
                }

                // convert to MeV-1
                s2 = s2 * 1e-3;
            }
        }
        if (m_CalibrationStyle == "Wmass" || m_CalibrationStyle == "Matrix") {
            if (hs1Trk) {
                int bin = hs1Trk->FindBin(eta, phi);
                s1 = hs1Trk->GetBinContent(bin);
                if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                    if (var == s1Up)
                        s1 += hs1Trk->GetBinError(bin);
                    else if (var == s1Down)
                        s1 -= hs1Trk->GetBinError(bin);
                }
                if (m_CalibrationStyle == "Matrix")
                    return s1;
            }

            if (m_s2Trk) {
                int bin = m_s2Trk->FindBin(eta, phi);
                s2 = m_s2Trk->GetBinContent(bin);
                if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                    if (var == s2Up)
                        s2 += m_s2Trk->GetBinError(bin);
                    else if (var == s2Down)
                        s2 -= m_s2Trk->GetBinError(bin);
                }
            }
        }
        /// here we read back the error scaling constants
        /// and reinterpret them as smearing factors.
        /// Used when no truth match is available.
        if (m_CalibrationStyle == "ErrorScaling") {
            double pCrit = -9999.;
            if (m_pCritTrk) {
                int bin = m_pCritTrk->FindBin(eta, 0);
                pCrit = m_pCritTrk->GetBinContent(bin) * 1000.;
            }
            double k = 0;
            if (hs1Trk) {
                int bin = hs1Trk->FindBin(eta, 0);
                k = hs1Trk->GetBinContent(bin);
            }
            double l = 0;
            if (m_s2Trk) {
                int bin = m_s2Trk->FindBin(eta, 0);
                l = m_s2Trk->GetBinContent(bin);
            }
            double sigmaScatMC = 0;
            if (m_auxSigmaScatTrk) {
                int bin = m_auxSigmaScatTrk->FindBin(eta, 0);
                sigmaScatMC = m_auxSigmaScatTrk->GetBinContent(bin);
            }
            s1 = sigmaScatMC * sqrt(pow(1 + k, 2) - 1);
            s2 = sigmaScatMC / pCrit * sqrt(pow(1 + k, 2) * pow(1 + l, 2) - 1);
        }
        if (s0 > 0)
            sigma2 += pow(s0 / pt, 2);
        if (s1 > 0)
            sigma2 += pow(s1, 2);
        if (s2 > 0) {
            sigma2 += pow(s2 * pt, 2);
        }
    }

    return sqrt(sigma2);
}

double MomentumCorrection::getErrorScaleCorr(double pt, double eta,
                                             VariationType, int, double ptTrue,
                                             double pTrue) const {
    if (ptTrue < 0) {
        /// no truth: Fallback to smearing
        return -1;
    }
    double pCrit = -9999.;
    if (m_pCritTrk) {
        int bin = m_pCritTrk->FindBin(eta, 0);
        if (m_pCritTrk->IsBinUnderflow(bin) || m_pCritTrk->IsBinOverflow(bin)) {
            cerr << " attempting to calibrate a muon at eta = " << eta
                 << ", outside the calibrated range of "
                 << m_pCritTrk->GetXaxis()->GetXmin() << " - "
                 << m_pCritTrk->GetXaxis()->GetXmax()
                 << ". Will not do anything. " << endl;
            return 0.;
        }
        pCrit = m_pCritTrk->GetBinContent(bin) * 1000.;
        /// TODO: Sys variations.
        /// Need to think how to best encode eigenvec. variations
    }
    double k = 0;
    if (m_s1Trk) {
        int bin = m_s1Trk->FindBin(eta, 0);
        k = m_s1Trk->GetBinContent(bin);
    }
    double l = 0;
    if (m_s2Trk) {
        int bin = m_s2Trk->FindBin(eta, 0);
        l = m_s2Trk->GetBinContent(bin);
    }
    return (1. - pTrue / (pt * cosh(eta))) *
           ((k + 1) * sqrt(1. + (pow(l + 1, 2) - 1) * pow(ptTrue / pCrit, 2) /
                                    (1. + pow(ptTrue / pCrit, 2))) -
            1.);
}

// Convention  : Emc -> Emc + Gaus(0, sigma)
// or (equiv.) : Emc -> Emc * (1 + sigma*Gaus(0, 1))

double MomentumCorrection::getResolutionCorrection(
    double pt, double eta, double phi, VariationType var, int binsyst, int seed,
    double ptTrue, double pTrue) {
    // only correct reso on MC.
    if (!m_isMC)
        return pt;

    double ptcorr = pt;
    if (var == None)
        return pt;

    if (seed != -1)
        m_random->SetSeed(seed);
    if (m_CalibrationStyle == "ErrorScaling" && ptTrue > 0) {
        double corr = getErrorScaleCorr(pt, eta, var, binsyst, ptTrue, pTrue);
        ptcorr = pt * (1. + corr);
    } else if (m_CalibrationStyle == "Matrix" && ptTrue > 0) {
        double scale1 = getScale(eta, phi, var, binsyst, false);
        double scale2 = getScale(eta, phi, var, binsyst, true);
        double beta1 = getResolution(pt, eta, phi, var, binsyst, false);
        double beta2 = getResolution(pt, eta, phi, var, binsyst, true);

        // first step
        ptcorr = scale1 * (ptTrue + (1. + beta1) * (pt - ptTrue));
        // second step
        if (m_dostep2)
            ptcorr =
                scale2 * (ptTrue + (1. + beta2) * (ptcorr - ptTrue)) * m_factor;
    } else {
        m_rn = m_random->Gaus(0., 1.);
        double sigma = getResolution(pt, eta, phi, var, binsyst);
        if (m_CalibrationStyle.starts_with("MCP")) {
            ptcorr = pt / (1. + m_rn * sigma);
            if (m_CalibrationStyle == "MCP_etaphi" && m_dostep2) {
                double sigma2 = getResolution(pt, eta, phi, var, binsyst, true);
                m_rn = m_random->Gaus(0., 1.);
                ptcorr = ptcorr / (1. + m_rn * sigma2);
            }
        } else if (m_CalibrationStyle == "Wmass" ||
                   m_CalibrationStyle ==
                       "ErrorScaling") {  // ErrorScaling if ptTrue <= 0
            ptcorr = pt * (1. + m_rn * sigma);
        }
    }
    return ptcorr;
}

double MomentumCorrection::getSystVariationWeight(double pt, double eta,
                                                  double phi, VariationType var,
                                                  int binsyst) const {

    double den = TMath::Gaus(m_rn, 0., 1.);
    double num = den;

    if (var > Nominal && var < aUp) {  // scale weight

        double da = getScaleCorrection(pt, eta, phi, var, binsyst) /
                        getScaleCorrection(pt, eta, phi) -
                    1.;
        num = TMath::Gaus(m_rn, da, 1.);

    } else if (var <= s2Down) {  // resolution weight

        double dc = getResolution(pt, eta, phi, var, binsyst) /
                    getResolution(pt, eta, phi);
        num = TMath::Gaus(m_rn, 0., dc);
    }

    return num / den;
}

int MomentumCorrection::getAlphaBin(double eta, double phi) const {

    int bin = -1;
    if (m_alpha)
        bin = m_alpha->FindBin(eta, phi);
    return bin;
}

int MomentumCorrection::getCCaloBin(double eta, double phi) const {

    int bin = -1;
    if (m_cCalo)
        bin = m_cCalo->FindBin(eta, phi);
    return bin;
}

MomentumCorrection::VariationType MomentumCorrection::toEnum(string mode) {

    if (mode == "Nominal")
        return Nominal;
    if (mode == "scaleUp")
        return scaleUp;
    if (mode == "scaleDown")
        return scaleDown;
    if (mode == "shiftUp")
        return shiftUp;
    if (mode == "shiftDown")
        return shiftDown;
    if (mode == "aUp")
        return aUp;
    if (mode == "aDown")
        return aDown;
    if (mode == "bUp")
        return bUp;
    if (mode == "bDown")
        return bDown;
    if (mode == "cUp")
        return cUp;
    if (mode == "cDown")
        return cDown;
    if (mode == "s0Up")
        return s0Up;
    if (mode == "s0Down")
        return s0Down;
    if (mode == "s1Up")
        return s1Up;
    if (mode == "s1Down")
        return s1Down;
    if (mode == "s2Up")
        return s2Up;
    if (mode == "s2Down")
        return s2Down;
    return None;
}

string MomentumCorrection::toString(MomentumCorrection::VariationType var) {

    if (var == Nominal)
        return "Nominal";
    if (var == scaleUp)
        return "scaleUp";
    if (var == scaleDown)
        return "scaleDown";
    if (var == shiftUp)
        return "shiftUp";
    if (var == shiftDown)
        return "shiftDown";
    if (var == aUp)
        return "aUp";
    if (var == aDown)
        return "aDown";
    if (var == bUp)
        return "bUp";
    if (var == bDown)
        return "bDown";
    if (var == cUp)
        return "cUp";
    if (var == cDown)
        return "cDown";
    if (var == s0Up)
        return "s0Up";
    if (var == s0Down)
        return "s0Down";
    if (var == s1Up)
        return "s1Up";
    if (var == s1Down)
        return "s1Down";
    if (var == s2Up)
        return "s2Up";
    if (var == s2Down)
        return "s2Down";
    return "None";
}

#endif
