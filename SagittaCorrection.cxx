#ifndef SAGITTACORRECTION_CXX
#define SAGITTACORRECTION_CXX

#include "include/SagittaCorrection.h"

#include <cmath>

#include "include/HistUtils.h"

SagittaCorrection::SagittaCorrection() {}

SagittaCorrection::~SagittaCorrection() {
    if (m_file && m_file->IsOpen())
        m_file->Close();
    if (m_file_L1 && m_file_L1->IsOpen())
        m_file_L1->Close();
}

using namespace HistUtils;

void SagittaCorrection::initialize(TString File, std::string histo_name_sagitta,
                                   std::string histo_name_uncOffset,
                                   std::string CalibrationStyle,
                                   bool applyOnData) {

    m_file = TFile::Open(File);
    if (m_file == NULL) {
        std::cout << "Sagitta correction file " << File << " not found!"
                  << std::endl;
        exit(10);
    }
    if (CalibrationStyle == "Wmass") {
        m_sagittaBias = Convert1DTo2D(m_file, histo_name_sagitta);
        m_uncOffset = Convert1DTo2D(m_file, histo_name_uncOffset);
        m_convfactor = 1e6;  // TeV-1 to MeV-1
        m_CalibrationStyle = "Wmass";
    } else if (CalibrationStyle == "MCP" || CalibrationStyle == "Matrix") {
        m_sagittaBias = (TH2D *)m_file->Get(histo_name_sagitta.c_str());
        m_uncOffset = (TH2D *)m_file->Get(histo_name_uncOffset.c_str());
        m_convfactor = 1e3;  // GeV-1 to MeV-1
        m_CalibrationStyle = "MCP";
    } else if (CalibrationStyle == "PseudoMass" ||
               CalibrationStyle == "ErrorScaling") {
        TString filename_L1(File);
        filename_L1.ReplaceAll("etasag_L2", "etaphisag_L1");
        m_file_L1 = TFile::Open(filename_L1);
        m_sagittaBias_L2 = (TH1D *)m_file->Get(histo_name_sagitta.c_str());
        m_sagittaBias = (TH2D *)m_file_L1->Get(histo_name_sagitta.c_str());
        m_uncOffset = Convert1DTo2D(m_file, histo_name_uncOffset, "");
        m_convfactor = 1e3;  // GeV-1 to MeV-1
        m_CalibrationStyle = "PseudoMass";
    } else {
        std::cout << "Sagitta Correction :: Calibration Style --> "
                  << CalibrationStyle
                  << " is not correctly set up, the options are MCP or Wmass"
                  << std::endl;
        exit(10);
    }
    if (m_sagittaBias == NULL) {
        std::cout << "Sagitta correction histogram not found!" << std::endl;
        exit(10);
    }
    if (m_uncOffset == NULL) {
        std::cout << "Sagitta correction uncertainty histogram not found!"
                  << std::endl;
        // exit(10);
    }

    m_isReady = true;

    m_applyOnData = applyOnData;

    return;
}

void SagittaCorrection::finalize() {

    m_file->Close();
    if (m_file_L1 && m_file_L1->IsOpen())
        m_file_L1->Close();
    return;
}

double SagittaCorrection::getSagittaBias(float eta, float phi, int step) {
    // PseudoMass for mZ uses p instead of pt: need to compute the corresponding
    // factor
    float etafactor = 1.;
    if (m_CalibrationStyle == "PseudoMass")
        etafactor = std::cosh(eta);

    if (m_CalibrationStyle == "PseudoMass" && step == 2) {
        if (m_sagittaBias_L2)
            return m_sagittaBias_L2->GetBinContent(
                       m_sagittaBias_L2->FindBin(eta, phi)) *
                   etafactor / m_convfactor;
        else
            return 0.;
    } else
        return m_sagittaBias->GetBinContent(m_sagittaBias->FindBin(eta, phi)) *
               etafactor / m_convfactor;
}

float SagittaCorrection::getSagittaCorrection(float pt, float eta, float phi,
                                              float charge, bool isMC,
                                              VariationType var, int binsyst) {
    // std::cout<<"Apply On Data " << m_applyOnData << std::endl;
    int bin = m_sagittaBias->FindBin(eta, phi);
    float deltaS = 0, deltaS_L1 = 0;

    if (m_CalibrationStyle != "PseudoMass")  // MCP or Wmass
        deltaS = getSagittaBias(eta, phi);
    else {
        deltaS_L1 = getSagittaBias(eta, phi, 1);  // L1 correction
        deltaS = getSagittaBias(eta, phi, 2);     // L2 correction
    }

    if (!isMC && m_applyOnData) {
        return applyCorrection(pt, charge, deltaS, deltaS_L1);
    } else if (isMC && !m_applyOnData) {  // NOT YET WORKING FOR PSEUDOMASS
        if (var == Nominal)
            return applyCorrection(pt, charge, deltaS, deltaS_L1, true);
        else if (var == OffsetUp) {
            deltaS += m_uncOffset->GetBinContent(bin) / m_convfactor;
            return applyCorrection(pt, charge, deltaS, deltaS_L1, true);
        } else if (var == OffsetDown) {
            deltaS -= m_uncOffset->GetBinContent(bin) / m_convfactor;
            return applyCorrection(pt, charge, deltaS, deltaS_L1, true);
        } else if (var > Nominal && binsyst > 0 && bin == binsyst) {
            if (var == statUp)
                deltaS += m_sagittaBias->GetBinError(bin) / m_convfactor;
            if (var == statDown)
                deltaS -= m_sagittaBias->GetBinError(bin) / m_convfactor;
            return applyCorrection(pt, charge, deltaS, deltaS_L1, true);
        }
    } else if (isMC && m_applyOnData) {
        // for PseudoMass, systs are only for the L2 part
        if (m_CalibrationStyle == "PseudoMass")
            deltaS_L1 = 0.;

        if (var == Nominal)
            return pt;
        else if (var == OffsetUp) {
            // m_uncOffset contains the varied sag bias for Pseudomass,
            // but the difference with nominal otherwise
            if (m_CalibrationStyle != "PseudoMass")
                deltaS = m_uncOffset->GetBinContent(bin) / m_convfactor;
            else {
                int bin2 = m_sagittaBias_L2->FindBin(eta);
                int bin_unc = m_uncOffset->FindBin(eta, phi);
                float etafactor = std::cosh(eta);
                deltaS = (m_uncOffset->GetBinContent(bin_unc) -
                          m_sagittaBias_L2->GetBinContent(bin2)) *
                         etafactor / m_convfactor;
            }
            return applyCorrection(pt, charge, deltaS, 0, true);
        } else if (var == OffsetDown) {
            // m_uncOffset contains the varied sag bias for Pseudomass,
            // but the difference with nominal otherwise
            if (m_CalibrationStyle != "PseudoMass")
                deltaS = -1. * m_uncOffset->GetBinContent(bin) / m_convfactor;
            else {
                int bin2 = m_sagittaBias_L2->FindBin(eta);
                int bin_unc = m_uncOffset->FindBin(eta, phi);
                float etafactor = std::cosh(eta);
                deltaS = -(m_uncOffset->GetBinContent(bin_unc) -
                           m_sagittaBias_L2->GetBinContent(bin2)) *
                         etafactor / m_convfactor;
            }
            return applyCorrection(pt, charge, deltaS, 0, true);
        } else if (var > Nominal && binsyst > 0 && bin == binsyst) {
            if (var == statUp)
                deltaS = m_sagittaBias->GetBinError(bin) / m_convfactor;
            if (var == statDown)
                deltaS = -1. * m_sagittaBias->GetBinError(bin) / m_convfactor;
            return applyCorrection(pt, charge, deltaS, 0, true);
        }
    }
    // case !isMC and !m_applyOnData
    return pt;
}

void SagittaCorrection::applySagittaCorrection(std::vector<float> *mu_pt,
                                               std::vector<float> *mu_eta,
                                               std::vector<float> *mu_phi,
                                               std::vector<float> *mu_charge,
                                               std::vector<float> *mu_pt_corr) {

    float temp_pt;
    mu_pt_corr->clear();
    for (unsigned int i = 0; i < mu_pt->size(); i++) {
        temp_pt = getSagittaCorrection((*mu_pt)[i], (*mu_eta)[i], (*mu_phi)[i],
                                       (int)(*mu_charge)[i]);
        mu_pt_corr->push_back(temp_pt);
    }

    return;
}
int SagittaCorrection::getDeltaBin(double eta, double phi) {

    int bin = -1;
    if (m_sagittaBias)
        bin = m_sagittaBias->FindBin(eta, phi);
    return bin;
}

SagittaCorrection::VariationType SagittaCorrection::toEnum(std::string mode) {

    if (mode == "Nominal")
        return Nominal;
    if (mode == "statUp")
        return statUp;
    if (mode == "statDown")
        return statDown;
    if (mode == "OffsetUp")
        return OffsetUp;
    if (mode == "OffsetDown")
        return OffsetDown;
    return None;
}

std::string SagittaCorrection::toString(SagittaCorrection::VariationType var) {

    if (var == Nominal)
        return "Nominal";
    if (var == statUp)
        return "statUp";
    if (var == statDown)
        return "statDown";
    if (var == OffsetUp)
        return "OffsetUp";
    if (var == OffsetDown)
        return "OffsetDown";
    return "None";
}

float SagittaCorrection::applyCorrection(float pt, int charge, float deltaS,
                                         float deltaS_L1, bool forsyst) {
    if (!forsyst) {
        if (m_CalibrationStyle == "MCP")
            return pt / (1. + deltaS * charge * pt);
        else if (m_CalibrationStyle == "Wmass")
            return pt * (1. - deltaS * charge * pt);
        else {  // PseudoMass
            double pt_L1 = pt / (1. + deltaS_L1 * charge * pt);
            return pt_L1 / (1. + deltaS * charge * pt_L1);
        }
    } else {
        if (m_CalibrationStyle == "MCP")
            return pt * (1. + deltaS * charge * pt);
        else if (m_CalibrationStyle == "Wmass")
            return pt / (1. - deltaS * charge * pt);
        else {  // PseudoMass
            double pt_L1 = pt * (1. + deltaS_L1 * charge * pt);
            return pt_L1 * (1. + deltaS * charge * pt_L1);
        }
    }
}

#endif
