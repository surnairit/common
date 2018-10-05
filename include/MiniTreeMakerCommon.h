#ifndef MINITREEMAKERCOMMON_H
#define MINITREEMAKERCOMMON_H

#include <string>
#include <map>
#include <iostream>

#include <TTree.h>


class MiniTreeMakerCommon {

  friend class MiniTreeMaker;
  friend class MiniTreeMaker13TeV;
  friend class Anahelp;
  friend class ElectronSelector;
  friend class MuonSelector;
  friend class EventSelector;
  friend class TruthSelector;
  friend class EventLoop;

 public: 

  MiniTreeMakerCommon(){};
  virtual ~MiniTreeMakerCommon(){};
  
 public:
  
  bool m_isMC;
  
  //eventwise variables
  std::map<std::string, float> * EventWeight;
  float    RunNumber;
  float    EvtNumber;
  float    vxp_z0;
  float    npv;
  float    nintime;
  float    bcid;
  float    lbn;
  float  actual_mu;
  unsigned int mcChannelNumber;
  bool   passTrigger_el;
  bool   passTrigger_mu;

  //jets "just for fun"
  std::vector<float> * jet_pt;
  std::vector<float> * jet_eta;
  std::vector<float> * jet_phi;

  //muon kinematics and variables
  std::vector<float> * mu_pt;
  std::vector<float> * mu_idpt;
  std::vector<float> * mu_ptloss;
  std::vector<float> * mu_eta;
  std::vector<float> * mu_phi;
  std::vector<float> * mu_charge;
  std::vector<float> * mu_d0sig;
  std::vector<float> * mu_delta_z0;
  std::vector< std::map<std::string, float> > * mu_isolation; //string = e.g. ptvarcone30, topoetcone20 (13 TeV analysis)
  std::vector<bool> * mu_isTight;
  std::vector<float> * mu_medium_recosf;
  std::vector<float> * mu_medium_recodataeff;
  std::vector<float> * mu_tight_recosf;
  std::vector<float> * mu_ttvasf;
  std::vector<float> * mu_isodataeff;
  std::vector<float> * mu_isosf;
  std::vector<float> * mu_trigsf;
  std::vector<float> * mu_trigmceff;
  std::vector<bool> * mu_trigMatch;
  std::vector<bool> * mu_inrecoil;

  //muon systematics
  std::vector< std::map<std::string, float> > * mu_syspt_vec;
  std::vector< std::map<std::string, float> > * mu_sysidpt_vec;
  std::vector< std::map<std::string, float> > * mu_systtvasf_vec;
  std::vector< std::map<std::string, float> > * mu_sys_medium_recosf_vec;
  std::vector< std::map<std::string, float> > * mu_sys_medium_recodataeff_vec;
  std::vector< std::map<std::string, float> > * mu_sys_tight_recosf_vec;
  std::vector< std::map<std::string, float> > * mu_sysisosf_vec;
  std::vector< std::map<std::string, float> > * mu_sysisodataeff_vec;
  std::vector< std::map<std::string, float> > * mu_systrigsf_vec;
  std::vector< std::map<std::string, float> > * mu_systrigmceff_vec;

  //electron kinematics and variables
  std::vector<float> * el_pt;
  std::vector<float> * el_eta;
  std::vector<float> * el_phi;
  std::vector<float> * el_qOverP;
  std::vector<float> * el_charge;
  std::vector<float> * el_d0sig;
  std::vector<float> * el_delta_z0;
  std::vector< std::map<std::string, float> > * el_isolation; //string = e.g. ptvarcone20, topoetcone20 (13 TeV analysis)
  std::vector<bool> * el_isTight;  
  std::vector<bool> * el_isMedium;
  std::vector<float> * el_recosf;
  std::vector<float> * el_loose_idsf;
  std::vector<float> * el_medium_idsf;
  std::vector<float> * el_tight_idsf;
  std::vector<float> * el_loose_isosf;
  std::vector<float> * el_medium_isosf;
  std::vector<float> * el_tight_isosf;
  std::vector<float> * el_loose_trigsf;
  std::vector<float> * el_loose_trigmceff;
  std::vector<float> * el_medium_trigsf;
  std::vector<float> * el_medium_trigmceff;
  std::vector<float> * el_tight_trigsf;
  std::vector<float> * el_tight_trigmceff;
  std::vector<bool> * el_trigMatch;
  std::vector<bool> * el_inrecoil;
  std::vector<bool> * el_inrecoil_loose;
  std::vector<bool> * el_inrecoil_medium;

  //electron systematics
  std::vector< std::map<std::string, float> > * el_syspt_vec;
  std::vector< std::map<std::string, float> > * el_sysrecosf_vec;
  std::vector< std::map<std::string, float> > * el_sys_loose_idsf_vec;
  std::vector< std::map<std::string, float> > * el_sys_loose_isosf_vec;
  std::vector< std::map<std::string, float> > * el_sys_loose_trigsf_vec;
  std::vector< std::map<std::string, float> > * el_sys_loose_trigmceff_vec;
  std::vector< std::map<std::string, float> > * el_sys_medium_idsf_vec;
  std::vector< std::map<std::string, float> > * el_sys_medium_isosf_vec;
  std::vector< std::map<std::string, float> > * el_sys_medium_trigsf_vec;
  std::vector< std::map<std::string, float> > * el_sys_medium_trigmceff_vec;
  std::vector< std::map<std::string, float> > * el_sys_tight_trigsf_vec;
  std::vector< std::map<std::string, float> > * el_sys_tight_trigmceff_vec;
  std::vector< std::map<std::string, float> > * el_sys_tight_idsf_vec;
  std::vector< std::map<std::string, float> > * el_sys_tight_isosf_vec;

  //recoil variables
  std::map<std::string, float> *u_pt;
  std::map<std::string, float> *u_phi;
  std::map<std::string, float> *u_sumet;
  int el_loose_u_ncones_removed;
  int el_medium_u_ncones_removed;
  int u_nPFO_charged;
  int u_nPFO_neutral;
  std::vector<float> * incl_mu_pt;
  std::vector<float> * incl_mu_idpt;
  std::vector<float> * incl_mu_ptloss;
  std::vector<float> * incl_mu_eta;
  std::vector<float> * incl_mu_phi;
  std::vector<float> * incl_mu_d0sig;
  std::vector<float> * incl_mu_delta_z0;

  //truth variables
  //truth recoil
  std::map<std::string, float> *tu_pt;
  std::map<std::string, float> *tu_phi;
  std::map<std::string, float> *tu_sumet;
  //truth leptons
  std::vector<float> * tlep_dressed_pt;
  std::vector<float> * tlep_dressed_eta;
  std::vector<float> * tlep_dressed_phi;
  std::vector<float> * tlep_dressed_e;
  std::vector<int> * tlep_dressed_pdgId;
  std::vector<float> * tlep_bare_pt;
  std::vector<float> * tlep_bare_eta;
  std::vector<float> * tlep_bare_phi;
  std::vector<float> * tlep_bare_e;
  std::vector<int> * tlep_bare_pdgId;
  std::vector<float> * tlep_born_pt;
  std::vector<float> * tlep_born_eta;
  std::vector<float> * tlep_born_phi;
  std::vector<float> * tlep_born_e;
  std::vector<int> * tlep_born_pdgId;
  std::vector<float> * tneutrino_pt;
  std::vector<float> * tneutrino_eta;
  std::vector<float> * tneutrino_phi;
  std::vector<float> * tneutrino_e;
  std::vector<int> * tneutrino_pdgId;
  //truth photons
  std::vector<float> * tphoton_pt;
  std::vector<float> * tphoton_eta;
  std::vector<float> * tphoton_phi;
  std::vector<float> * tphoton_e;
  //truth jets
  std::vector<float> * tjet_pt;
  std::vector<float> * tjet_eta;
  std::vector<float> * tjet_phi;
  std::vector<float> * tjet_e;
  //truth boson
  float   tboson_pt;
  float   tboson_eta;
  float   tboson_phi;
  float   tboson_e;
  int   tboson_pdgId;
  //incoming partons
  int tparton_pdgId1;
  int tparton_pdgId2;

  // MET and HR from JET/MET 
  int NumOfChsPFOsAllInEvent;
  int NumOfChsPFOsAllInEvent_neutralPFOsOnly;
  int NumOfChsPFOsAllInEvent_chargedPFOsOnly;
  float SumChsPFOsAllInEvent_Pt;
  float SumChsPFOsAllInEvent_Pt_neutralPFOsOnly;
  float SumChsPFOsAllInEvent_Pt_chargedPFOsOnly;
                             
  int NumOfChsPFOsInMaps;
  int NumOfChsPFOsInMaps_neutralPFOsOnly;     
  int NumOfChsPFOsInMaps_chargedPFOsOnly;
  float SumOfChsPFOsInMap_Pt;
  float SumOfChsPFOsInMap_Pt_neutralPFOsOnly;
  float SumOfChsPFOsInMap_Pt_chargedPFOsOnly;

  float finalClusMet_met;
  float finalClusMet_met_corr;
  float finalClusMet_sumet;
  float finalClusMet_phi;
  float finalClusMet_x;
  float finalClusMet_y;

  float softClusMet_HR; 
  float softClusMet_HR_x;  
  float softClusMet_HR_y;  
  float softClusMet_HR_SumEt; 
  float softClusMet_HR_Phi;

  float MET_Plus_HR_tranverse;

  float Ut_from_MET;
  float LeptonSumPt_fromMET_toMHR;

  float LeptonSumPt_fromMET_toMHR_x;
  float LeptonSumPt_fromMET_toMHR_y; 
  float MET_plus_HR_x;
  float MET_plus_HR_y; 
  float MET_plus_HR_abs;

  float HR_minus_MET_x;
  float HR_minus_MET_y;
  float HR_minus_MET_abs;

  float elPt_LeptForMET;
  float elEta_LeptForMET;

  float muPt_LeptForMET;
  float muEta_LeptForMET;

  int NgoodRecoilLeps_forMET;    
  int NgoodRecoilLeps_el_forMET; 
  int NgoodRecoilLeps_mu_forMET; 

  float mT_VB_square_jetmet; 
  float mT_VB_jetmet;

  float sum_leps_phi_jetmet;
  float MET_phi_jetmet;
  float cos_dphi_jetmet;
 

  // HR variables from MiniTreemaker
  int NofPFOemAll_CharPlusNeutr;        
  int NofPFOemAll_NeutralOnly;          
  int NofPFOemAll_ChargedOnly;                               
  float SumofPtPFOemAll_CharPlusNeutr;   
  float SumofPtPFOemAll_NeutralOnly;    
  float SumofPtPFOemAll_ChargedOnly;

  int NofPFOemInMaps_CharPlusNeutr;       
  int NofPFOemInMaps_NeutralOnly;       
  int NofPFOemInMaps_ChargedOnly;
  float SumofPtPFOemInMaps_CharPlusNeutr;
  float SumofPtPFOemInMaps_NeutralOnly; 
  float SumofPtPFOemInMaps_ChargedOnly;


  float Ut_pfo_corr_originalHR;
  float Ut_pfo_corr_originalHR_x;
  float Ut_pfo_corr_originalHR_y;

  float Ut_pfo_nocorr_originalHR;
  float Ut_pfo_nocorr_originalHR_x;
  float Ut_pfo_nocorr_originalHR_y;

  float Ut_pfoem_corr_originalHR;
  float Ut_pfoem_corr_originalHR_x;
  float Ut_pfoem_corr_originalHR_y;

  float Ut_pfoem_nocorr_originalHR;
  float Ut_pfoem_nocorr_originalHR_x;
  float Ut_pfoem_nocorr_originalHR_y;

  float Ut_PFOem_nocorr_reCalc_for_Louis;

  float Sumnpfoem_all_x_for_Louis;    
  float Sumnpfoem_all_y_for_Louis;
  float Sumcpfoem_all_x_for_Louis;    
  float Sumcpfoem_all_y_for_Louis;
  float Sumnpfoem_inmaps_x_for_Louis; 
  float Sumnpfoem_inmaps_y_for_Louis;
  float Sumcpfoem_inmaps_x_for_Louis; 
  float Sumcpfoem_inmaps_y_for_Louis;

  float SumChsPFOsAllInEvent_neutralPFOsOnly_x;   
  float SumChsPFOsAllInEvent_neutralPFOsOnly_y;
  float SumChsPFOsAllInEvent_chargedPFOsOnly_x;       
  float SumChsPFOsAllInEvent_chargedPFOsOnly_y;
  float SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_x; 
  float SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_y;
  float SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_x; 
  float SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_y;
  float Ut_reCalc_from_PFOs_for_Louis;

  float MET_from_HR_PFO_corr;
  float MET_from_HR_PFO_corr_x;  
  float MET_from_HR_PFO_corr_y;

  float MET_from_HR_PFO_nocorr;
  float MET_from_HR_PFO_nocorr_x;  
  float MET_from_HR_PFO_nocorr_y;

  float MET_from_HR_PFOem_corr;
  float MET_from_HR_PFOem_corr_x;
  float MET_from_HR_PFOem_corr_y;    

  float MET_from_HR_PFOem_nocorr;
  float MET_from_HR_PFOem_nocorr_x;  
  float MET_from_HR_PFOem_nocorr_y;

  float LeptonSumPt_fromHR_toMET;
  float LeptonSumPt_fromHR_toMET_x; 
  float LeptonSumPt_fromHR_toMET_y; 
  float MET_plus_HR_minitree_x;     
  float MET_plus_HR_minitree_y; 
  float MET_plus_HR_minitree_abs;

  float LepPt_forHR;
  float LepEta_forHR;
  float LepPhi_forHR;

  float ElPt_forHR;
  float ElEta_forHR;

  float MuPt_forHR;
  float MuEta_forHR;

  int NgoodRecoilLeps_forHR;
  int NgoodRecoilLeps_el_forHR;
  int NgoodRecoilLeps_mu_forHR;

  float Ut_parallel_athena_abs;  
  float Ut_perp_athena_abs;
  float Bias_athena_abs;
  float Bias_athena_x;
  float Bias_athena_y;


  float UpfoemNocorPar_plus_PZinTranPlane_HRsoftware;
  float Ut_pfoem_nocorr_parallel_abs;
  float Ut_pfoem_nocorr_perp_abs;
  float Bias_MiniTreeM_abs;
  float Bias_MiniTreeM_x;
  float Bias_MiniTreeM_y;
  float ScalSumEt_pfoem_all;

  float mT_VB_square_minitreem;
  float mT_VB_minitreem;

  float sum_leps_phi_minitreem;
  float MET_pfoem_nocorr_phi_minitreem;
  float cos_dphi_minitreem;


  //float ue_correction_fromHR;
  //float ue_correction_fromMETtool;

  // -------



  TTree *t;

  void initialiseTree(TTree* tree=NULL) {
    
    if(tree==NULL) {
      
      std::cout << "MiniTreeMakerCommon : creating tree for output" << std::endl;
      t = new TTree("treeAnaWZ","Tree for W mass analysis");
      
      t->Branch("EventWeight",&EventWeight);
      t->Branch("RunNumber",&RunNumber);
      t->Branch("EvtNumber",&EvtNumber);
      t->Branch("vxp_z0",&vxp_z0);
      t->Branch("npv",&npv);
      t->Branch("nintime",&nintime);
      t->Branch("bcid",&bcid);
      t->Branch("lbn",&lbn);
      t->Branch("actual_mu",&actual_mu);
      t->Branch("mcChannelNumber",&mcChannelNumber);
      t->Branch("passTrigger_el",&passTrigger_el);
      t->Branch("passTrigger_mu",&passTrigger_mu);
      
      t->Branch("mu_pt",&mu_pt);
      t->Branch("mu_idpt",&mu_idpt);
      t->Branch("mu_ptloss",&mu_ptloss);
      t->Branch("mu_eta",&mu_eta);
      t->Branch("mu_phi",&mu_phi);
      t->Branch("mu_charge",&mu_charge);
      t->Branch("mu_d0sig",&mu_d0sig);
      t->Branch("mu_delta_z0",&mu_delta_z0);
      t->Branch("mu_isolation",&mu_isolation);
      t->Branch("mu_isTight",&mu_isTight);
      t->Branch("mu_medium_recodataeff",&mu_medium_recodataeff);
      t->Branch("mu_medium_recosf",&mu_medium_recosf);
      t->Branch("mu_tight_recosf",&mu_tight_recosf);
      t->Branch("mu_ttvasf",&mu_ttvasf);
      t->Branch("mu_isodataeff",&mu_isodataeff);
      t->Branch("mu_isosf",&mu_isosf);
      t->Branch("mu_trigsf",&mu_trigsf);
      t->Branch("mu_trigmceff",&mu_trigmceff);
      t->Branch("mu_trigMatch",&mu_trigMatch);
      t->Branch("mu_inrecoil",&mu_inrecoil);
      t->Branch("mu_syspt_vec",&mu_syspt_vec);
      t->Branch("mu_sysidpt_vec",&mu_sysidpt_vec);
      t->Branch("mu_sys_medium_recosf_vec",&mu_sys_medium_recosf_vec);
      t->Branch("mu_sys_medium_recodataeff_vec",&mu_sys_medium_recodataeff_vec);
      t->Branch("mu_sys_tight_recosf_vec",&mu_sys_tight_recosf_vec);
      t->Branch("mu_systtvasf_vec",&mu_systtvasf_vec);
      t->Branch("mu_sysisodataeff_vec",&mu_sysisodataeff_vec);
      t->Branch("mu_sysisosf_vec",&mu_sysisosf_vec);
      t->Branch("mu_systrigsf_vec",&mu_systrigsf_vec);
      t->Branch("mu_systrigmceff_vec",&mu_systrigmceff_vec);
      
      t->Branch("el_pt",&el_pt);
      t->Branch("el_eta",&el_eta);
      t->Branch("el_phi",&el_phi);
      t->Branch("el_qOverP",&el_qOverP);
      t->Branch("el_charge",&el_charge);
      t->Branch("el_d0sig",&el_d0sig);
      t->Branch("el_delta_z0",&el_delta_z0);
      t->Branch("el_isolation",&el_isolation);
      t->Branch("el_isTight",&el_isTight);
      t->Branch("el_isMedium",&el_isMedium);
      t->Branch("el_recosf",&el_recosf);
      t->Branch("el_loose_idsf",&el_loose_idsf);
      t->Branch("el_loose_isosf",&el_loose_isosf);
      t->Branch("el_loose_trigsf",&el_loose_trigsf);
      t->Branch("el_loose_trigmceff",&el_loose_trigmceff);
      t->Branch("el_medium_idsf",&el_medium_idsf);
      t->Branch("el_medium_isosf",&el_medium_isosf);
      t->Branch("el_medium_trigsf",&el_medium_trigsf);
      t->Branch("el_medium_trigmceff",&el_medium_trigmceff);
      t->Branch("el_tight_trigsf",&el_tight_trigsf);
      t->Branch("el_tight_trigmceff",&el_tight_trigmceff);
      t->Branch("el_tight_idsf",&el_tight_idsf);
      t->Branch("el_tight_isosf",&el_tight_isosf);
      t->Branch("el_trigMatch",&el_trigMatch);
      t->Branch("el_inrecoil",&el_inrecoil);
      t->Branch("el_inrecoil_loose",&el_inrecoil_loose);
      t->Branch("el_inrecoil_medium",&el_inrecoil_medium);
      t->Branch("el_syspt_vec",&el_syspt_vec);
      t->Branch("el_sysrecosf_vec",&el_sysrecosf_vec);
      t->Branch("el_sys_loose_idsf_vec",&el_sys_loose_idsf_vec);
      t->Branch("el_sys_loose_isosf_vec",&el_sys_loose_isosf_vec);
      t->Branch("el_sys_loose_trigsf_vec",&el_sys_loose_trigsf_vec);
      t->Branch("el_sys_loose_trigmceff_vec",&el_sys_loose_trigmceff_vec);
      t->Branch("el_sys_medium_idsf_vec",&el_sys_medium_idsf_vec);
      t->Branch("el_sys_medium_isosf_vec",&el_sys_medium_isosf_vec);
      t->Branch("el_sys_medium_trigsf_vec",&el_sys_medium_trigsf_vec);
      t->Branch("el_sys_medium_trigmceff_vec",&el_sys_medium_trigmceff_vec);
      t->Branch("el_sys_tight_trigsf_vec",&el_sys_tight_trigsf_vec);
      t->Branch("el_sys_tight_trigmceff_vec",&el_sys_tight_trigmceff_vec);
      t->Branch("el_sys_tight_idsf_vec",&el_sys_tight_idsf_vec);
      t->Branch("el_sys_tight_isosf_vec",&el_sys_tight_isosf_vec);
      
      t->Branch("u_pt",&u_pt);
      t->Branch("u_phi",&u_phi);
      t->Branch("u_sumet",&u_sumet);
      t->Branch("el_loose_u_ncones_removed",&el_loose_u_ncones_removed);
      t->Branch("el_medium_u_ncones_removed",&el_medium_u_ncones_removed);
      t->Branch("u_nPFO_charged",&u_nPFO_charged);
      t->Branch("u_nPFO_neutral",&u_nPFO_neutral);
      //all medium muons with pT > 5 GeV
      t->Branch("incl_mu_pt",&incl_mu_pt);
      t->Branch("incl_mu_ptloss",&incl_mu_ptloss);
      t->Branch("incl_mu_idpt",&incl_mu_idpt);
      t->Branch("incl_mu_eta",&incl_mu_eta);
      t->Branch("incl_mu_phi",&incl_mu_phi);
      t->Branch("incl_mu_d0sig",&incl_mu_d0sig);
      t->Branch("incl_mu_delta_z0",&incl_mu_delta_z0);
      
      t->Branch("jet_pt",&jet_pt);
      t->Branch("jet_eta",&jet_eta);
      t->Branch("jet_phi",&jet_phi);


      t->Branch("NumOfChsPFOsAllInEvent",&NumOfChsPFOsAllInEvent);
      t->Branch("NumOfChsPFOsAllInEvent_neutralPFOsOnly",&NumOfChsPFOsAllInEvent_neutralPFOsOnly);
      t->Branch("NumOfChsPFOsAllInEvent_chargedPFOsOnly",&NumOfChsPFOsAllInEvent_chargedPFOsOnly);
      t->Branch("SumChsPFOsAllInEvent_Pt",&SumChsPFOsAllInEvent_Pt);
      t->Branch("SumChsPFOsAllInEvent_Pt_neutralPFOsOnly",&SumChsPFOsAllInEvent_Pt_neutralPFOsOnly);
      t->Branch("SumChsPFOsAllInEvent_Pt_chargedPFOsOnly",&SumChsPFOsAllInEvent_Pt_chargedPFOsOnly); 

      t->Branch("NumOfChsPFOsInMaps",&NumOfChsPFOsInMaps); 
      t->Branch("NumOfChsPFOsInMaps_neutralPFOsOnly",&NumOfChsPFOsInMaps_neutralPFOsOnly); 
      t->Branch("NumOfChsPFOsInMaps_chargedPFOsOnly",&NumOfChsPFOsInMaps_chargedPFOsOnly); 
      t->Branch("SumOfChsPFOsInMap_Pt",&SumOfChsPFOsInMap_Pt);                         
      t->Branch("SumOfChsPFOsInMap_Pt_neutralPFOsOnly",&SumOfChsPFOsInMap_Pt_neutralPFOsOnly); 
      t->Branch("SumOfChsPFOsInMap_Pt_chargedPFOsOnly",&SumOfChsPFOsInMap_Pt_chargedPFOsOnly); 


      t->Branch("finalClusMet_met",&finalClusMet_met);
      t->Branch("finalClusMet_met_corr",&finalClusMet_met_corr);      
      t->Branch("finalClusMet_sumet",&finalClusMet_sumet);
      t->Branch("finalClusMet_phi",&finalClusMet_phi);
      t->Branch("finalClusMet_x",&finalClusMet_x);
      t->Branch("finalClusMet_y",&finalClusMet_y);

      t->Branch("Ut_from_MET",&Ut_from_MET);
      t->Branch("LeptonSumPt_fromMET_toMHR",&LeptonSumPt_fromMET_toMHR);

      t->Branch("LeptonSumPt_fromMET_toMHR_x",&LeptonSumPt_fromMET_toMHR_x);
      t->Branch("LeptonSumPt_fromMET_toMHR_y",&LeptonSumPt_fromMET_toMHR_y);
      t->Branch("MET_plus_HR_x",&MET_plus_HR_x);
      t->Branch("MET_plus_HR_y",&MET_plus_HR_y);
      t->Branch("MET_plus_HR_abs",&MET_plus_HR_abs);

      t->Branch("HR_minus_MET_x",&HR_minus_MET_x);
      t->Branch("HR_minus_MET_y",&HR_minus_MET_y);
      t->Branch("HR_minus_MET_abs",&HR_minus_MET_abs);

      t->Branch("softClusMet_HR",&softClusMet_HR);
      t->Branch("softClusMet_HR_x",&softClusMet_HR_x);
      t->Branch("softClusMet_HR_y",&softClusMet_HR_y);
      t->Branch("softClusMet_HR_SumEt",&softClusMet_HR_SumEt);
      t->Branch("softClusMet_HR_Phi",&softClusMet_HR_Phi);

      t->Branch("MET_Plus_HR_tranverse",&MET_Plus_HR_tranverse);


      t->Branch("NofPFOemAll_CharPlusNeutr",&NofPFOemAll_CharPlusNeutr);
      t->Branch("NofPFOemAll_NeutralOnly",&NofPFOemAll_NeutralOnly);
      t->Branch("NofPFOemAll_ChargedOnly",&NofPFOemAll_ChargedOnly);
      t->Branch("SumofPtPFOemAll_CharPlusNeutr",&SumofPtPFOemAll_CharPlusNeutr);
      t->Branch("SumofPtPFOemAll_NeutralOnly",&SumofPtPFOemAll_NeutralOnly);
      t->Branch("SumofPtPFOemAll_ChargedOnly",&SumofPtPFOemAll_ChargedOnly);

      t->Branch("NofPFOemInMaps_CharPlusNeutr",&NofPFOemInMaps_CharPlusNeutr);
      t->Branch("NofPFOemInMaps_NeutralOnly",&NofPFOemInMaps_NeutralOnly);
      t->Branch("NofPFOemInMaps_ChargedOnly",&NofPFOemInMaps_ChargedOnly);
      t->Branch("SumofPtPFOemInMaps_CharPlusNeutr",&SumofPtPFOemInMaps_CharPlusNeutr);
      t->Branch("SumofPtPFOemInMaps_NeutralOnly",&SumofPtPFOemInMaps_NeutralOnly);
      t->Branch("SumofPtPFOemInMaps_ChargedOnly",&SumofPtPFOemInMaps_ChargedOnly);

     
      t->Branch("Ut_pfo_corr_originalHR",&Ut_pfo_corr_originalHR);
      t->Branch("Ut_pfo_corr_originalHR_x",&Ut_pfo_corr_originalHR_x);
      t->Branch("Ut_pfo_corr_originalHR_y",&Ut_pfo_corr_originalHR_y);

      t->Branch("Ut_pfo_nocorr_originalHR",&Ut_pfo_nocorr_originalHR);
      t->Branch("Ut_pfo_nocorr_originalHR_x",&Ut_pfo_nocorr_originalHR_x);
      t->Branch("Ut_pfo_nocorr_originalHR_y",&Ut_pfo_nocorr_originalHR_y);

      t->Branch("Ut_pfoem_corr_originalHR",&Ut_pfoem_corr_originalHR);
      t->Branch("Ut_pfoem_corr_originalHR_x",&Ut_pfoem_corr_originalHR_x);
      t->Branch("Ut_pfoem_corr_originalHR_y",&Ut_pfoem_corr_originalHR_y);

      t->Branch("Ut_pfoem_nocorr_originalHR",&Ut_pfoem_nocorr_originalHR);
      t->Branch("Ut_pfoem_nocorr_originalHR_x",&Ut_pfoem_nocorr_originalHR_x);
      t->Branch("Ut_pfoem_nocorr_originalHR_y",&Ut_pfoem_nocorr_originalHR_y);

      t->Branch("Ut_PFOem_nocorr_reCalc_for_Louis",&Ut_PFOem_nocorr_reCalc_for_Louis);

      t->Branch("Sumnpfoem_all_x_for_Louis",&Sumnpfoem_all_x_for_Louis);
      t->Branch("Sumnpfoem_all_y_for_Louis",&Sumnpfoem_all_y_for_Louis);
      t->Branch("Sumcpfoem_all_x_for_Louis",&Sumcpfoem_all_x_for_Louis);
      t->Branch("Sumcpfoem_all_y_for_Louis",&Sumcpfoem_all_y_for_Louis);
      t->Branch("Sumnpfoem_inmaps_x_for_Louis",&Sumnpfoem_inmaps_x_for_Louis);
      t->Branch("Sumnpfoem_inmaps_y_for_Louis",&Sumnpfoem_inmaps_y_for_Louis);
      t->Branch("Sumcpfoem_inmaps_x_for_Louis",&Sumcpfoem_inmaps_x_for_Louis);
      t->Branch("Sumcpfoem_inmaps_y_for_Louis",&Sumcpfoem_inmaps_y_for_Louis);

      t->Branch("SumChsPFOsAllInEvent_neutralPFOsOnly_x",&SumChsPFOsAllInEvent_neutralPFOsOnly_x);
      t->Branch("SumChsPFOsAllInEvent_neutralPFOsOnly_y",&SumChsPFOsAllInEvent_neutralPFOsOnly_y);
      t->Branch("SumChsPFOsAllInEvent_chargedPFOsOnly_x",&SumChsPFOsAllInEvent_chargedPFOsOnly_x);
      t->Branch("SumChsPFOsAllInEvent_chargedPFOsOnly_y",&SumChsPFOsAllInEvent_chargedPFOsOnly_y);
      t->Branch("SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_x",&SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_x);
      t->Branch("SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_y",&SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_y);
      t->Branch("SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_x",&SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_x);
      t->Branch("SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_y",&SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_y);
      t->Branch("Ut_reCalc_from_PFOs_for_Louis",&Ut_reCalc_from_PFOs_for_Louis);    

      // MET from our HR (U)
      t->Branch("MET_from_HR_PFO_corr",&MET_from_HR_PFO_corr);
      t->Branch("MET_from_HR_PFO_corr_x",&MET_from_HR_PFO_corr_x);
      t->Branch("MET_from_HR_PFO_corr_y",&MET_from_HR_PFO_corr_y);

      t->Branch("MET_from_HR_PFO_nocorr",&MET_from_HR_PFO_nocorr);
      t->Branch("MET_from_HR_PFO_nocorr_x",&MET_from_HR_PFO_nocorr_x);
      t->Branch("MET_from_HR_PFO_nocorr_y",&MET_from_HR_PFO_nocorr_y);           

      t->Branch("MET_from_HR_PFOem_corr",&MET_from_HR_PFOem_corr);
      t->Branch("MET_from_HR_PFOem_corr_x",&MET_from_HR_PFOem_corr_x);
      t->Branch("MET_from_HR_PFOem_corr_y",&MET_from_HR_PFOem_corr_y);      

      t->Branch("MET_from_HR_PFOem_nocorr",&MET_from_HR_PFOem_nocorr);
      t->Branch("MET_from_HR_PFOem_nocorr_x",&MET_from_HR_PFOem_nocorr_x);
      t->Branch("MET_from_HR_PFOem_nocorr_y",&MET_from_HR_PFOem_nocorr_y);

      t->Branch("LeptonSumPt_fromHR_toMET",&LeptonSumPt_fromHR_toMET);
      t->Branch("LeptonSumPt_fromHR_toMET_x",&LeptonSumPt_fromHR_toMET_x); 
      t->Branch("LeptonSumPt_fromHR_toMET_y",&LeptonSumPt_fromHR_toMET_y);
      t->Branch("MET_plus_HR_minitree_x",&MET_plus_HR_minitree_x);
      t->Branch("MET_plus_HR_minitree_y",&MET_plus_HR_minitree_y);
      t->Branch("MET_plus_HR_minitree_abs",&MET_plus_HR_minitree_abs);     

     //t->Branch("ue_correction_fromHR",&ue_correction_fromHR);
     //t->Branch("ue_correction_fromMETtool",&ue_correction_fromMETtool);

      t->Branch("elPt_LeptForMET",&elPt_LeptForMET);
      t->Branch("elEta_LeptForMET",&elEta_LeptForMET);

      t->Branch("muPt_LeptForMET",&muPt_LeptForMET);
      t->Branch("muEta_LeptForMET",&muEta_LeptForMET);

      t->Branch("LepPt_forHR",&LepPt_forHR);
      t->Branch("LepEta_forHR",&LepEta_forHR);
      t->Branch("LepPhi_forHR",&LepPhi_forHR);

      t->Branch("ElPt_forHR",&ElPt_forHR);
      t->Branch("ElEta_forHR",&ElEta_forHR);
      t->Branch("MuPt_forHR",&MuPt_forHR);
      t->Branch("MuEta_forHR",&MuEta_forHR);

      t->Branch("NgoodRecoilLeps_forMET",&NgoodRecoilLeps_forMET);
      t->Branch("NgoodRecoilLeps_el_forMET",&NgoodRecoilLeps_el_forMET);
      t->Branch("NgoodRecoilLeps_mu_forMET",&NgoodRecoilLeps_mu_forMET);

      t->Branch("mT_VB_square_jetmet",&mT_VB_square_jetmet);
      t->Branch("mT_VB_jetmet",&mT_VB_jetmet); 

      t->Branch("sum_leps_phi_jetmet",&sum_leps_phi_jetmet);
      t->Branch("MET_phi_jetmet",&MET_phi_jetmet); 
      t->Branch("cos_dphi_jetmet",&cos_dphi_jetmet);
           

      
      t->Branch("NgoodRecoilLeps_forHR",&NgoodRecoilLeps_forHR);
      t->Branch("NgoodRecoilLeps_el_forHR",&NgoodRecoilLeps_el_forHR);
      t->Branch("NgoodRecoilLeps_mu_forHR",&NgoodRecoilLeps_mu_forHR);
  
      t->Branch("Ut_parallel_athena_abs",&Ut_parallel_athena_abs);
      t->Branch("Ut_perp_athena_abs",&Ut_perp_athena_abs);

      t->Branch("Bias_athena_abs",&Bias_athena_abs);
      t->Branch("Bias_athena_x",&Bias_athena_x);
      t->Branch("Bias_athena_y",&Bias_athena_y);
 
      t->Branch("Ut_pfoem_nocorr_parallel_abs",&Ut_pfoem_nocorr_parallel_abs);
      t->Branch("Ut_pfoem_nocorr_perp_abs",&Ut_pfoem_nocorr_perp_abs);

      t->Branch("Bias_MiniTreeM_abs",&Bias_MiniTreeM_abs);
      t->Branch("Bias_MiniTreeM_x",&Bias_MiniTreeM_x);
      t->Branch("Bias_MiniTreeM_y",&Bias_MiniTreeM_y);
      t->Branch("ScalSumEt_pfoem_all",&ScalSumEt_pfoem_all);      

      t->Branch("mT_VB_square_minitreem",&mT_VB_square_minitreem);
      t->Branch("mT_VB_minitreem",&mT_VB_minitreem);

      t->Branch("sum_leps_phi_minitreem",&sum_leps_phi_minitreem);
      t->Branch("MET_pfoem_nocorr_phi_minitreem",&MET_pfoem_nocorr_phi_minitreem);
      t->Branch("cos_dphi_minitreem",&cos_dphi_minitreem);


      

     
      if(m_isMC) {
	
	t->Branch("tu_pt",&tu_pt);
	t->Branch("tu_phi",&tu_phi);
	t->Branch("tu_sumet",&tu_sumet);
	
	t->Branch("tjet_pt",&tjet_pt);
	t->Branch("tjet_eta",&tjet_eta);
	t->Branch("tjet_phi",&tjet_phi);
	t->Branch("tjet_e",&tjet_e);
	
	t->Branch("tboson_pt",&tboson_pt);
	t->Branch("tboson_eta",&tboson_eta);
	t->Branch("tboson_phi",&tboson_phi);
	t->Branch("tboson_e",&tboson_e);
	t->Branch("tboson_pdgId",&tboson_pdgId);
	
	t->Branch("tphoton_pt",&tphoton_pt);
	t->Branch("tphoton_eta",&tphoton_eta);
	t->Branch("tphoton_phi",&tphoton_phi);
	t->Branch("tphoton_e",&tphoton_e);
	
	t->Branch("tlep_dressed_pt",&tlep_dressed_pt);
	t->Branch("tlep_dressed_eta",&tlep_dressed_eta);
	t->Branch("tlep_dressed_phi",&tlep_dressed_phi);
	t->Branch("tlep_dressed_e",&tlep_dressed_e);
	t->Branch("tlep_dressed_pdgId",&tlep_dressed_pdgId);
	
	t->Branch("tlep_bare_pt",&tlep_bare_pt);
	t->Branch("tlep_bare_eta",&tlep_bare_eta);
	t->Branch("tlep_bare_phi",&tlep_bare_phi);
	t->Branch("tlep_bare_e",&tlep_bare_e);
	t->Branch("tlep_bare_pdgId",&tlep_bare_pdgId);
	
	t->Branch("tlep_born_pt",&tlep_born_pt);
	t->Branch("tlep_born_eta",&tlep_born_eta);
	t->Branch("tlep_born_phi",&tlep_born_phi);
	t->Branch("tlep_born_e",&tlep_born_e);
	t->Branch("tlep_born_pdgId",&tlep_born_pdgId);
	
	t->Branch("tneutrino_pt",&tneutrino_pt);
	t->Branch("tneutrino_eta",&tneutrino_eta);
	t->Branch("tneutrino_phi",&tneutrino_phi);
	t->Branch("tneutrino_e",&tneutrino_e);
	t->Branch("tneutrino_pdgId",&tneutrino_pdgId);
	
	t->Branch("tparton_pdgId1",&tparton_pdgId1);
	t->Branch("tparton_pdgId2",&tparton_pdgId2);
	
      } // isMC
      
    } else { 
      
      std::cout << "MiniTreeMakerCommon : reading tree on input" << std::endl;
      t = tree;
      
      t->SetBranchAddress("EventWeight",&EventWeight);
      t->SetBranchAddress("RunNumber",&RunNumber);
      t->SetBranchAddress("EvtNumber",&EvtNumber);
      t->SetBranchAddress("vxp_z0",&vxp_z0);
      t->SetBranchAddress("npv",&npv);
      t->SetBranchAddress("nintime",&nintime);
      t->SetBranchAddress("bcid",&bcid);
      t->SetBranchAddress("lbn",&lbn);
      t->SetBranchAddress("actual_mu",&actual_mu);
      t->SetBranchAddress("mcChannelNumber",&mcChannelNumber);
      t->SetBranchAddress("passTrigger_el",&passTrigger_el);
      t->SetBranchAddress("passTrigger_mu",&passTrigger_mu);
      
      t->SetBranchAddress("mu_pt",&mu_pt);
      t->SetBranchAddress("mu_idpt",&mu_idpt);
      t->SetBranchAddress("mu_ptloss",&mu_ptloss);
      t->SetBranchAddress("mu_eta",&mu_eta);
      t->SetBranchAddress("mu_phi",&mu_phi);
      t->SetBranchAddress("mu_charge",&mu_charge);
      t->SetBranchAddress("mu_d0sig",&mu_d0sig);
      t->SetBranchAddress("mu_delta_z0",&mu_delta_z0);
      t->SetBranchAddress("mu_isolation",&mu_isolation);
      t->SetBranchAddress("mu_isTight",&mu_isTight);
      t->SetBranchAddress("mu_medium_recosf",&mu_medium_recosf);
      t->SetBranchAddress("mu_tight_recosf",&mu_tight_recosf);
      t->SetBranchAddress("mu_ttvasf",&mu_ttvasf);
      t->SetBranchAddress("mu_isosf",&mu_isosf);
      t->SetBranchAddress("mu_trigsf",&mu_trigsf);
      t->SetBranchAddress("mu_trigmceff",&mu_trigmceff);
      t->SetBranchAddress("mu_trigMatch",&mu_trigMatch);
      t->SetBranchAddress("mu_inrecoil",&mu_inrecoil);
      t->SetBranchAddress("mu_syspt_vec",&mu_syspt_vec);
      t->SetBranchAddress("mu_sysidpt_vec",&mu_sysidpt_vec);
      t->SetBranchAddress("mu_sys_medium_recodataeff_vec",&mu_sys_medium_recodataeff_vec);
      t->SetBranchAddress("mu_sys_medium_recosf_vec",&mu_sys_medium_recosf_vec);
      t->SetBranchAddress("mu_sys_tight_recosf_vec",&mu_sys_tight_recosf_vec);
      t->SetBranchAddress("mu_systtvasf_vec",&mu_systtvasf_vec);
      t->SetBranchAddress("mu_sysisosf_vec",&mu_sysisosf_vec);
      t->SetBranchAddress("mu_sysisodataeff_vec",&mu_sysisodataeff_vec);
      t->SetBranchAddress("mu_systrigsf_vec",&mu_systrigsf_vec);
      t->SetBranchAddress("mu_systrigmceff_vec",&mu_systrigmceff_vec);
      
      t->SetBranchAddress("el_pt",&el_pt);
      t->SetBranchAddress("el_eta",&el_eta);
      t->SetBranchAddress("el_phi",&el_phi);
      t->SetBranchAddress("el_qOverP",&el_qOverP);
      t->SetBranchAddress("el_charge",&el_charge);
      t->SetBranchAddress("el_d0sig",&el_d0sig);
      t->SetBranchAddress("el_delta_z0",&el_delta_z0);
      t->SetBranchAddress("el_isolation",&el_isolation);
      t->SetBranchAddress("el_isTight",&el_isTight);
      t->SetBranchAddress("el_isMedium",&el_isMedium);
      t->SetBranchAddress("el_recosf",&el_recosf);
      t->SetBranchAddress("el_loose_idsf",&el_loose_idsf);
      t->SetBranchAddress("el_loose_isosf",&el_loose_isosf);
      t->SetBranchAddress("el_loose_trigsf",&el_loose_trigsf);
      t->SetBranchAddress("el_loose_trigmceff",&el_loose_trigmceff);
      t->SetBranchAddress("el_medium_idsf",&el_medium_idsf);
      t->SetBranchAddress("el_medium_isosf",&el_medium_isosf);
      t->SetBranchAddress("el_medium_trigsf",&el_medium_trigsf);
      t->SetBranchAddress("el_medium_trigmceff",&el_medium_trigmceff);
      t->SetBranchAddress("el_tight_trigsf",&el_tight_trigsf);
      t->SetBranchAddress("el_tight_trigmceff",&el_tight_trigmceff);
      t->SetBranchAddress("el_tight_idsf",&el_tight_idsf);
      t->SetBranchAddress("el_tight_isosf",&el_tight_isosf);
      t->SetBranchAddress("el_trigMatch",&el_trigMatch);
      t->SetBranchAddress("el_inrecoil",&el_inrecoil);
      t->SetBranchAddress("el_inrecoil_loose",&el_inrecoil_loose);
      t->SetBranchAddress("el_inrecoil_medium",&el_inrecoil_medium);
      t->SetBranchAddress("el_syspt_vec",&el_syspt_vec);
      t->SetBranchAddress("el_sysrecosf_vec",&el_sysrecosf_vec);
      t->SetBranchAddress("el_sys_loose_idsf_vec",&el_sys_loose_idsf_vec);
      t->SetBranchAddress("el_sys_loose_isosf_vec",&el_sys_loose_isosf_vec);
      t->SetBranchAddress("el_sys_loose_trigsf_vec",&el_sys_loose_trigsf_vec);
      t->SetBranchAddress("el_sys_loose_trigmceff_vec",&el_sys_loose_trigmceff_vec);
      t->SetBranchAddress("el_sys_medium_idsf_vec",&el_sys_medium_idsf_vec);
      t->SetBranchAddress("el_sys_medium_isosf_vec",&el_sys_medium_isosf_vec);
      t->SetBranchAddress("el_sys_medium_trigsf_vec",&el_sys_medium_trigsf_vec);
      t->SetBranchAddress("el_sys_medium_trigmceff_vec",&el_sys_medium_trigmceff_vec);
      t->SetBranchAddress("el_sys_tight_trigsf_vec",&el_sys_tight_trigsf_vec);
      t->SetBranchAddress("el_sys_tight_trigmceff_vec",&el_sys_tight_trigmceff_vec);
      t->SetBranchAddress("el_sys_tight_idsf_vec",&el_sys_tight_idsf_vec);
      t->SetBranchAddress("el_sys_tight_isosf_vec",&el_sys_tight_isosf_vec);
      
      t->SetBranchAddress("u_pt",&u_pt);
      t->SetBranchAddress("u_phi",&u_phi);
      t->SetBranchAddress("u_sumet",&u_sumet);
      t->SetBranchAddress("el_loose_u_ncones_removed",&el_loose_u_ncones_removed);
      t->SetBranchAddress("el_medium_u_ncones_removed",&el_medium_u_ncones_removed);
      t->SetBranchAddress("u_nPFO_charged",&u_nPFO_charged);
      t->SetBranchAddress("u_nPFO_neutral",&u_nPFO_neutral);
      //all medium muons with pT > 5 GeV
      t->SetBranchAddress("incl_mu_pt",&incl_mu_pt);
      t->SetBranchAddress("incl_mu_ptloss",&incl_mu_ptloss);
      t->SetBranchAddress("incl_mu_idpt",&incl_mu_idpt);
      t->SetBranchAddress("incl_mu_eta",&incl_mu_eta);
      t->SetBranchAddress("incl_mu_phi",&incl_mu_phi);
      t->SetBranchAddress("incl_mu_d0sig",&incl_mu_d0sig);
      t->SetBranchAddress("incl_mu_delta_z0",&incl_mu_delta_z0);


      t->SetBranchAddress("NumOfChsPFOsAllInEvent",&NumOfChsPFOsAllInEvent);
      t->SetBranchAddress("NumOfChsPFOsAllInEvent_neutralPFOsOnly",&NumOfChsPFOsAllInEvent_neutralPFOsOnly);
      t->SetBranchAddress("NumOfChsPFOsAllInEvent_chargedPFOsOnly",&NumOfChsPFOsAllInEvent_chargedPFOsOnly);
      t->SetBranchAddress("SumChsPFOsAllInEvent_Pt",&SumChsPFOsAllInEvent_Pt);
      t->SetBranchAddress("SumChsPFOsAllInEvent_Pt_neutralPFOsOnly",&SumChsPFOsAllInEvent_Pt_neutralPFOsOnly);
      t->SetBranchAddress("SumChsPFOsAllInEvent_Pt_chargedPFOsOnly",&SumChsPFOsAllInEvent_Pt_chargedPFOsOnly);

      t->SetBranchAddress("NumOfChsPFOsInMaps",&NumOfChsPFOsInMaps);
      t->SetBranchAddress("NumOfChsPFOsInMaps_neutralPFOsOnly",&NumOfChsPFOsInMaps_neutralPFOsOnly);
      t->SetBranchAddress("NumOfChsPFOsInMaps_chargedPFOsOnly",&NumOfChsPFOsInMaps_chargedPFOsOnly);
      t->SetBranchAddress("SumOfChsPFOsInMap_Pt",&SumOfChsPFOsInMap_Pt);
      t->SetBranchAddress("SumOfChsPFOsInMap_Pt_neutralPFOsOnly",&SumOfChsPFOsInMap_Pt_neutralPFOsOnly);
      t->SetBranchAddress("SumOfChsPFOsInMap_Pt_chargedPFOsOnly",&SumOfChsPFOsInMap_Pt_chargedPFOsOnly);


      t->SetBranchAddress("finalClusMet_met",&finalClusMet_met);
      t->SetBranchAddress("finalClusMet_met_corr",&finalClusMet_met_corr);      
      t->SetBranchAddress("finalClusMet_sumet",&finalClusMet_sumet);     
      t->SetBranchAddress("finalClusMet_phi",&finalClusMet_phi);
      t->SetBranchAddress("finalClusMet_x",&finalClusMet_x);
      t->SetBranchAddress("finalClusMet_y",&finalClusMet_y); 
      t->SetBranchAddress("Ut_from_MET",&Ut_from_MET);
      t->SetBranchAddress("LeptonSumPt_fromMET_toMHR",&LeptonSumPt_fromMET_toMHR);


      t->SetBranchAddress("LeptonSumPt_fromMET_toMHR_x",&LeptonSumPt_fromMET_toMHR_x);
      t->SetBranchAddress("LeptonSumPt_fromMET_toMHR_y",&LeptonSumPt_fromMET_toMHR_y);
      t->SetBranchAddress("MET_plus_HR_x",&MET_plus_HR_x);
      t->SetBranchAddress("MET_plus_HR_y",&MET_plus_HR_y);
      t->SetBranchAddress("MET_plus_HR_abs",&MET_plus_HR_abs);

      t->SetBranchAddress("HR_minus_MET_x",&HR_minus_MET_x);
      t->SetBranchAddress("HR_minus_MET_y",&HR_minus_MET_y);
      t->SetBranchAddress("HR_minus_MET_abs",&HR_minus_MET_abs);

      t->SetBranchAddress("softClusMet_HR",&softClusMet_HR);
      t->SetBranchAddress("softClusMet_HR_x",&softClusMet_HR_x);
      t->SetBranchAddress("softClusMet_HR_y",&softClusMet_HR_y);
      t->SetBranchAddress("softClusMet_HR_SumEt",&softClusMet_HR_SumEt);
      t->SetBranchAddress("softClusMet_HR_Phi",&softClusMet_HR_Phi);

      t->SetBranchAddress("MET_Plus_HR_tranverse",&MET_Plus_HR_tranverse);


      t->SetBranchAddress("NofPFOemAll_CharPlusNeutr",&NofPFOemAll_CharPlusNeutr);
      t->SetBranchAddress("NofPFOemAll_NeutralOnly",&NofPFOemAll_NeutralOnly);
      t->SetBranchAddress("NofPFOemAll_ChargedOnly",&NofPFOemAll_ChargedOnly);
      t->SetBranchAddress("SumofPtPFOemAll_CharPlusNeutr",&SumofPtPFOemAll_CharPlusNeutr);
      t->SetBranchAddress("SumofPtPFOemAll_NeutralOnly",&SumofPtPFOemAll_NeutralOnly);
      t->SetBranchAddress("SumofPtPFOemAll_ChargedOnly",&SumofPtPFOemAll_ChargedOnly);

      t->SetBranchAddress("NofPFOemInMaps_CharPlusNeutr",&NofPFOemInMaps_CharPlusNeutr);
      t->SetBranchAddress("NofPFOemInMaps_NeutralOnly",&NofPFOemInMaps_NeutralOnly);
      t->SetBranchAddress("NofPFOemInMaps_ChargedOnly",&NofPFOemInMaps_ChargedOnly);
      t->SetBranchAddress("SumofPtPFOemInMaps_CharPlusNeutr",&SumofPtPFOemInMaps_CharPlusNeutr);
      t->SetBranchAddress("SumofPtPFOemInMaps_NeutralOnly",&SumofPtPFOemInMaps_NeutralOnly);
      t->SetBranchAddress("SumofPtPFOemInMaps_ChargedOnly",&SumofPtPFOemInMaps_ChargedOnly);


      t->SetBranchAddress("Ut_pfo_corr_originalHR",&Ut_pfo_corr_originalHR);
      t->SetBranchAddress("Ut_pfo_corr_originalHR_x",&Ut_pfo_corr_originalHR_x);
      t->SetBranchAddress("Ut_pfo_corr_originalHR_y",&Ut_pfo_corr_originalHR_y);

      t->SetBranchAddress("Ut_pfo_nocorr_originalHR",&Ut_pfo_nocorr_originalHR);
      t->SetBranchAddress("Ut_pfo_nocorr_originalHR_x",&Ut_pfo_nocorr_originalHR_x);
      t->SetBranchAddress("Ut_pfo_nocorr_originalHR_y",&Ut_pfo_nocorr_originalHR_y);

      t->SetBranchAddress("Ut_pfoem_corr_originalHR",&Ut_pfoem_corr_originalHR);
      t->SetBranchAddress("Ut_pfoem_corr_originalHR_x",&Ut_pfoem_corr_originalHR_x);
      t->SetBranchAddress("Ut_pfoem_corr_originalHR_y",&Ut_pfoem_corr_originalHR_y);

      t->SetBranchAddress("Ut_pfoem_nocorr_originalHR",&Ut_pfoem_nocorr_originalHR);
      t->SetBranchAddress("Ut_pfoem_nocorr_originalHR_x",&Ut_pfoem_nocorr_originalHR_x);
      t->SetBranchAddress("Ut_pfoem_nocorr_originalHR_y",&Ut_pfoem_nocorr_originalHR_y);

      t->SetBranchAddress("Ut_PFOem_nocorr_reCalc_for_Louis",&Ut_PFOem_nocorr_reCalc_for_Louis);

      t->SetBranchAddress("Sumnpfoem_all_x_for_Louis",&Sumnpfoem_all_x_for_Louis);
      t->SetBranchAddress("Sumnpfoem_all_y_for_Louis",&Sumnpfoem_all_y_for_Louis);
      t->SetBranchAddress("Sumcpfoem_all_x_for_Louis",&Sumcpfoem_all_x_for_Louis);
      t->SetBranchAddress("Sumcpfoem_all_y_for_Louis",&Sumcpfoem_all_y_for_Louis);
      t->SetBranchAddress("Sumnpfoem_inmaps_x_for_Louis",&Sumnpfoem_inmaps_x_for_Louis);
      t->SetBranchAddress("Sumnpfoem_inmaps_y_for_Louis",&Sumnpfoem_inmaps_y_for_Louis);
      t->SetBranchAddress("Sumcpfoem_inmaps_x_for_Louis",&Sumcpfoem_inmaps_x_for_Louis);
      t->SetBranchAddress("Sumcpfoem_inmaps_y_for_Louis",&Sumcpfoem_inmaps_y_for_Louis);

      t->SetBranchAddress("SumChsPFOsAllInEvent_neutralPFOsOnly_x",&SumChsPFOsAllInEvent_neutralPFOsOnly_x);
      t->SetBranchAddress("SumChsPFOsAllInEvent_neutralPFOsOnly_y",&SumChsPFOsAllInEvent_neutralPFOsOnly_y);
      t->SetBranchAddress("SumChsPFOsAllInEvent_chargedPFOsOnly_x",&SumChsPFOsAllInEvent_chargedPFOsOnly_x);
      t->SetBranchAddress("SumChsPFOsAllInEvent_chargedPFOsOnly_y",&SumChsPFOsAllInEvent_chargedPFOsOnly_y);
      t->SetBranchAddress("SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_x",&SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_x);
      t->SetBranchAddress("SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_y",&SumOfChsPFOsInMapOfAllElec_neutralPFOsOnly_y);
      t->SetBranchAddress("SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_x",&SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_x);
      t->SetBranchAddress("SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_y",&SumOfChsPFOsInMapOfAllElec_chargedPFOsOnly_y);
      t->SetBranchAddress("Ut_reCalc_from_PFOs_for_Louis",&Ut_reCalc_from_PFOs_for_Louis);

      t->SetBranchAddress("MET_from_HR_PFO_corr",&MET_from_HR_PFO_corr);
      t->SetBranchAddress("MET_from_HR_PFO_corr_x",&MET_from_HR_PFO_corr_x);
      t->SetBranchAddress("MET_from_HR_PFO_corr_y",&MET_from_HR_PFO_corr_y);      

      t->SetBranchAddress("MET_from_HR_PFO_nocorr",&MET_from_HR_PFO_nocorr);
      t->SetBranchAddress("MET_from_HR_PFO_nocorr_x",&MET_from_HR_PFO_nocorr_x);
      t->SetBranchAddress("MET_from_HR_PFO_nocorr_y",&MET_from_HR_PFO_nocorr_y);

      t->SetBranchAddress("MET_from_HR_PFOem_corr",&MET_from_HR_PFOem_corr);
      t->SetBranchAddress("MET_from_HR_PFOem_corr_x",&MET_from_HR_PFOem_corr_x);
      t->SetBranchAddress("MET_from_HR_PFOem_corr_y",&MET_from_HR_PFOem_corr_y);

      t->SetBranchAddress("MET_from_HR_PFOem_nocorr",&MET_from_HR_PFOem_nocorr);
      t->SetBranchAddress("MET_from_HR_PFOem_nocorr_x",&MET_from_HR_PFOem_nocorr_x);
      t->SetBranchAddress("MET_from_HR_PFOem_nocorr_y",&MET_from_HR_PFOem_nocorr_y);            

      t->SetBranchAddress("LeptonSumPt_fromHR_toMET",&LeptonSumPt_fromHR_toMET);
      t->SetBranchAddress("LeptonSumPt_fromHR_toMET_x",&LeptonSumPt_fromHR_toMET_x);
      t->SetBranchAddress("LeptonSumPt_fromHR_toMET_y",&LeptonSumPt_fromHR_toMET_y);
      t->SetBranchAddress("MET_plus_HR_minitree_x",&MET_plus_HR_minitree_x);
      t->SetBranchAddress("MET_plus_HR_minitree_y",&MET_plus_HR_minitree_y);
      t->SetBranchAddress("MET_plus_HR_minitree_abs",&MET_plus_HR_minitree_abs);
 
      //t->SetBranchAddress("ue_correction_fromHR",&ue_correction_fromHR);
      //t->SetBranchAddress("ue_correction_fromMETtool",&ue_correction_fromMETtool);

      t->SetBranchAddress("elPt_LeptForMET",&elPt_LeptForMET);
      t->SetBranchAddress("elEta_LeptForMET",&elEta_LeptForMET);      

      t->SetBranchAddress("muPt_LeptForMET",&muPt_LeptForMET); 
      t->SetBranchAddress("muEta_LeptForMET",&muEta_LeptForMET);

      t->SetBranchAddress("LepPt_forHR",&LepPt_forHR);
      t->SetBranchAddress("LepEta_forHR",&LepEta_forHR);
      t->SetBranchAddress("LepPhi_forHR",&LepPhi_forHR);

      t->SetBranchAddress("ElPt_forHR",&ElPt_forHR);
      t->SetBranchAddress("ElEta_forHR",&ElEta_forHR);
      t->SetBranchAddress("MuPt_forHR",&MuPt_forHR);
      t->SetBranchAddress("MuEta_forHR",&MuEta_forHR); 

      t->SetBranchAddress("NgoodRecoilLeps_forMET",&NgoodRecoilLeps_forMET);
      t->SetBranchAddress("NgoodRecoilLeps_el_forMET",&NgoodRecoilLeps_el_forMET);
      t->SetBranchAddress("NgoodRecoilLeps_mu_forMET",&NgoodRecoilLeps_mu_forMET); 

      t->SetBranchAddress("mT_VB_square_jetmet",&mT_VB_square_jetmet);
      t->SetBranchAddress("mT_VB_jetmet",&mT_VB_jetmet);

      t->SetBranchAddress("sum_leps_phi_jetmet",&sum_leps_phi_jetmet);
      t->SetBranchAddress("MET_phi_jetmet",&MET_phi_jetmet);
      t->SetBranchAddress("cos_dphi_jetmet",&cos_dphi_jetmet);
         

      t->SetBranchAddress("NgoodRecoilLeps_forHR",&NgoodRecoilLeps_forHR);
      t->SetBranchAddress("NgoodRecoilLeps_el_forHR",&NgoodRecoilLeps_el_forHR);
      t->SetBranchAddress("NgoodRecoilLeps_mu_forHR",&NgoodRecoilLeps_mu_forHR);      

      t->SetBranchAddress("Ut_parallel_athena_abs",&Ut_parallel_athena_abs);
      t->SetBranchAddress("Ut_perp_athena_abs",&Ut_perp_athena_abs);

      t->SetBranchAddress("Bias_athena_abs",&Bias_athena_abs);
      t->SetBranchAddress("Bias_athena_x",&Bias_athena_x);
      t->SetBranchAddress("Bias_athena_y",&Bias_athena_y);

      t->SetBranchAddress("Ut_pfoem_nocorr_parallel_abs",&Ut_pfoem_nocorr_parallel_abs); 
      t->SetBranchAddress("Ut_pfoem_nocorr_perp_abs",&Ut_pfoem_nocorr_perp_abs);

      t->SetBranchAddress("Bias_MiniTreeM_abs",&Bias_MiniTreeM_abs);
      t->SetBranchAddress("Bias_MiniTreeM_x",&Bias_MiniTreeM_x);
      t->SetBranchAddress("Bias_MiniTreeM_y",&Bias_MiniTreeM_y);
      t->SetBranchAddress("ScalSumEt_pfoem_all",&ScalSumEt_pfoem_all); 

      t->SetBranchAddress("mT_VB_square_minitreem",&mT_VB_square_minitreem); 
      t->SetBranchAddress("mT_VB_minitreem",&mT_VB_minitreem);

      t->SetBranchAddress("sum_leps_phi_minitreem",&sum_leps_phi_minitreem);
      t->SetBranchAddress("MET_pfoem_nocorr_phi_minitreem",&MET_pfoem_nocorr_phi_minitreem);
      t->SetBranchAddress("cos_dphi_minitreem",&cos_dphi_minitreem);
      


      t->SetBranchAddress("jet_pt",&jet_pt);
      t->SetBranchAddress("jet_eta",&jet_eta);
      t->SetBranchAddress("jet_phi",&jet_phi);
      
      if(m_isMC) {
	
	t->SetBranchAddress("tu_pt",&tu_pt);
	t->SetBranchAddress("tu_phi",&tu_phi);
	t->SetBranchAddress("tu_sumet",&tu_sumet);
	
	t->SetBranchAddress("tjet_pt",&tjet_pt);
	t->SetBranchAddress("tjet_eta",&tjet_eta);
	t->SetBranchAddress("tjet_phi",&tjet_phi);
	t->SetBranchAddress("tjet_e",&tjet_e);
	
	t->SetBranchAddress("tboson_pt",&tboson_pt);
	t->SetBranchAddress("tboson_eta",&tboson_eta);
	t->SetBranchAddress("tboson_phi",&tboson_phi);
	t->SetBranchAddress("tboson_e",&tboson_e);
	t->SetBranchAddress("tboson_pdgId",&tboson_pdgId);
	
	t->SetBranchAddress("tphoton_pt",&tphoton_pt);
	t->SetBranchAddress("tphoton_eta",&tphoton_eta);
	t->SetBranchAddress("tphoton_phi",&tphoton_phi);
	t->SetBranchAddress("tphoton_e",&tphoton_e);
	
	t->SetBranchAddress("tlep_dressed_pt",&tlep_dressed_pt);
	t->SetBranchAddress("tlep_dressed_eta",&tlep_dressed_eta);
	t->SetBranchAddress("tlep_dressed_phi",&tlep_dressed_phi);
	t->SetBranchAddress("tlep_dressed_e",&tlep_dressed_e);
	t->SetBranchAddress("tlep_dressed_pdgId",&tlep_dressed_pdgId);
	
	t->SetBranchAddress("tlep_bare_pt",&tlep_bare_pt);
	t->SetBranchAddress("tlep_bare_eta",&tlep_bare_eta);
	t->SetBranchAddress("tlep_bare_phi",&tlep_bare_phi);
	t->SetBranchAddress("tlep_bare_e",&tlep_bare_e);
	t->SetBranchAddress("tlep_bare_pdgId",&tlep_bare_pdgId);
	
	t->SetBranchAddress("tlep_born_pt",&tlep_born_pt);
	t->SetBranchAddress("tlep_born_eta",&tlep_born_eta);
	t->SetBranchAddress("tlep_born_phi",&tlep_born_phi);
	t->SetBranchAddress("tlep_born_e",&tlep_born_e);
	t->SetBranchAddress("tlep_born_pdgId",&tlep_born_pdgId);
	
	t->SetBranchAddress("tneutrino_pt",&tneutrino_pt);
	t->SetBranchAddress("tneutrino_eta",&tneutrino_eta);
	t->SetBranchAddress("tneutrino_phi",&tneutrino_phi);
	t->SetBranchAddress("tneutrino_e",&tneutrino_e);
	t->SetBranchAddress("tneutrino_pdgId",&tneutrino_pdgId);
	
	t->SetBranchAddress("tparton_pdgId1",&tparton_pdgId1);
	t->SetBranchAddress("tparton_pdgId2",&tparton_pdgId2);
	
      } // isMC

    }
    
  }
  
 public:
  
  void initVec() {
    
    EventWeight = new std::map<std::string, float>();
    u_pt = new std::map<std::string, float>();
    u_phi = new std::map<std::string, float>();
    u_sumet = new std::map<std::string, float>();

    jet_pt = new std::vector<float>();
    jet_eta = new std::vector<float>();
    jet_phi = new std::vector<float>();

    mu_pt = new std::vector<float>();
    mu_idpt = new std::vector<float>();
    mu_ptloss = new std::vector<float>();
    mu_eta = new std::vector<float>();
    mu_phi = new std::vector<float>();
    mu_charge = new std::vector<float>();
    mu_d0sig = new std::vector<float>();
    mu_delta_z0 = new std::vector<float>();
    mu_isolation = new std::vector< std::map<std::string, float> >();
    mu_isTight = new std::vector<bool>();
    mu_medium_recosf = new std::vector<float>();
    mu_medium_recodataeff = new std::vector<float>();
    mu_tight_recosf = new std::vector<float>();
    mu_ttvasf = new std::vector<float>();
    mu_isosf = new std::vector<float>();
    mu_isodataeff = new std::vector<float>();
    mu_trigsf = new std::vector<float>();
    mu_trigmceff = new std::vector<float>();
    mu_trigMatch = new std::vector<bool>();
    mu_inrecoil = new std::vector<bool>();
    mu_syspt_vec = new std::vector< std::map<std::string, float> >();
    mu_sysidpt_vec = new std::vector< std::map<std::string, float> >();
    mu_sys_medium_recodataeff_vec = new std::vector< std::map<std::string, float> >();
    mu_sys_medium_recosf_vec = new std::vector< std::map<std::string, float> >();
    mu_sys_tight_recosf_vec = new std::vector< std::map<std::string, float> >();
    mu_systtvasf_vec = new std::vector< std::map<std::string, float> >();
    mu_sysisosf_vec = new std::vector< std::map<std::string, float> >();
    mu_sysisodataeff_vec = new std::vector< std::map<std::string, float> >();
    mu_systrigsf_vec = new std::vector< std::map<std::string, float> >();
    mu_systrigmceff_vec = new std::vector< std::map<std::string, float> >();

    el_pt = new std::vector<float>();
    el_eta = new std::vector<float>();
    el_phi = new std::vector<float>();
    el_qOverP = new std::vector<float>();
    el_charge = new std::vector<float>();
    el_d0sig = new std::vector<float>();
    el_delta_z0 = new std::vector<float>();
    el_isolation = new std::vector< std::map<std::string, float> >();
    el_isTight = new std::vector<bool>();
    el_isMedium = new std::vector<bool>();
    el_recosf = new std::vector<float>();
    el_loose_idsf = new std::vector<float>();
    el_loose_isosf = new std::vector<float>();
    el_loose_trigsf = new std::vector<float>();
    el_loose_trigmceff = new std::vector<float>();
    el_medium_idsf = new std::vector<float>();
    el_medium_isosf = new std::vector<float>();
    el_medium_trigsf = new std::vector<float>();
    el_medium_trigmceff = new std::vector<float>();
    el_tight_trigsf = new std::vector<float>();
    el_tight_trigmceff = new std::vector<float>();
    el_tight_idsf = new std::vector<float>();
    el_tight_isosf = new std::vector<float>();
    el_trigMatch = new std::vector<bool>();
    el_inrecoil = new std::vector<bool>();
    el_inrecoil_loose = new std::vector<bool>();
    el_inrecoil_medium = new std::vector<bool>();

    el_syspt_vec = new std::vector< std::map<std::string, float> >();
    el_sysrecosf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_loose_idsf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_loose_isosf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_loose_trigsf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_loose_trigmceff_vec = new std::vector< std::map<std::string, float> >();
    el_sys_medium_idsf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_medium_isosf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_medium_trigsf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_medium_trigmceff_vec = new std::vector< std::map<std::string, float> >();
    el_sys_tight_trigsf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_tight_trigmceff_vec = new std::vector< std::map<std::string, float> >();
    el_sys_tight_idsf_vec = new std::vector< std::map<std::string, float> >();
    el_sys_tight_isosf_vec = new std::vector< std::map<std::string, float> >();

    incl_mu_pt = new std::vector<float>();
    incl_mu_idpt = new std::vector<float>();
    incl_mu_ptloss = new std::vector<float>();
    incl_mu_eta = new std::vector<float>();
    incl_mu_phi = new std::vector<float>();
    incl_mu_d0sig = new std::vector<float>();
    incl_mu_delta_z0 = new std::vector<float>();

    if(m_isMC) {

      tu_pt = new std::map<std::string, float>();
      tu_phi = new std::map<std::string, float>();
      tu_sumet = new std::map<std::string, float>();
  
      tlep_dressed_pt = new std::vector<float>();
      tlep_dressed_eta = new std::vector<float>();
      tlep_dressed_phi = new std::vector<float>();
      tlep_dressed_e = new std::vector<float>();
      tlep_dressed_pdgId = new std::vector<int>();
      tlep_bare_pt = new std::vector<float>();
      tlep_bare_eta = new std::vector<float>();
      tlep_bare_phi = new std::vector<float>();
      tlep_bare_e = new std::vector<float>();
      tlep_bare_pdgId = new std::vector<int>();
      tlep_born_pt = new std::vector<float>();
      tlep_born_eta = new std::vector<float>();
      tlep_born_phi = new std::vector<float>();
      tlep_born_e = new std::vector<float>();
      tlep_born_pdgId = new std::vector<int>();
      tneutrino_pt = new std::vector<float>();
      tneutrino_eta = new std::vector<float>();
      tneutrino_phi = new std::vector<float>();
      tneutrino_e = new std::vector<float>();
      tneutrino_pdgId = new std::vector<int>();
      tphoton_pt = new std::vector<float>();
      tphoton_eta = new std::vector<float>();
      tphoton_phi = new std::vector<float>();
      tphoton_e = new std::vector<float>();
      tjet_pt = new std::vector<float>();
      tjet_eta = new std::vector<float>();
      tjet_phi = new std::vector<float>();
      tjet_e = new std::vector<float>();

    }

  };

  void clearVec() {
    
    jet_pt->clear();
    jet_eta->clear();
    jet_phi->clear();
    mcChannelNumber = 0;
    EventWeight->clear();
    mu_pt->clear();
    mu_idpt->clear();
    mu_ptloss->clear();
    mu_eta->clear();
    mu_phi->clear();
    mu_charge->clear();
    mu_d0sig->clear();
    mu_delta_z0->clear();
    mu_isolation->clear();
    mu_isTight->clear();
    mu_medium_recodataeff->clear();
    mu_medium_recosf->clear();
    mu_tight_recosf->clear();
    mu_ttvasf->clear();
    mu_isosf->clear();
    mu_isodataeff->clear();
    mu_trigsf->clear();
    mu_trigmceff->clear();
    mu_trigMatch->clear();
    mu_inrecoil->clear();
    mu_syspt_vec->clear();
    mu_sysidpt_vec->clear();
    mu_sys_medium_recosf_vec->clear();
    mu_sys_medium_recodataeff_vec->clear();
    mu_sys_tight_recosf_vec->clear();
    mu_systtvasf_vec->clear();
    mu_sysisosf_vec->clear();
    mu_sysisodataeff_vec->clear();
    mu_systrigsf_vec->clear();
    mu_systrigmceff_vec->clear();

    el_pt->clear();
    el_eta->clear();
    el_phi->clear();
    el_qOverP->clear();
    el_charge->clear();
    el_d0sig->clear();
    el_delta_z0->clear();
    el_isolation->clear();
    el_isTight->clear();
    el_isMedium->clear();
    el_recosf->clear();
    el_loose_idsf->clear();
    el_loose_isosf->clear();
    el_loose_trigsf->clear();
    el_loose_trigmceff->clear();
    el_medium_idsf->clear();
    el_medium_isosf->clear();
    el_medium_trigsf->clear();
    el_medium_trigmceff->clear();
    el_tight_trigsf->clear();
    el_tight_trigmceff->clear();
    el_tight_idsf->clear();
    el_tight_isosf->clear();
    el_trigMatch->clear();
    el_inrecoil->clear();
    el_inrecoil_loose->clear();
    el_inrecoil_medium->clear();

    el_syspt_vec->clear();
    el_sysrecosf_vec->clear();
    el_sys_loose_idsf_vec->clear();
    el_sys_loose_isosf_vec->clear();
    el_sys_loose_trigsf_vec->clear();
    el_sys_loose_trigmceff_vec->clear();
    el_sys_medium_idsf_vec->clear();
    el_sys_medium_isosf_vec->clear();
    el_sys_medium_trigsf_vec->clear();
    el_sys_medium_trigmceff_vec->clear();
    el_sys_tight_trigsf_vec->clear();
    el_sys_tight_trigmceff_vec->clear();
    el_sys_tight_idsf_vec->clear();
    el_sys_tight_isosf_vec->clear();

    u_pt->clear();
    el_loose_u_ncones_removed = -1;
    el_medium_u_ncones_removed = -1;
    u_nPFO_charged = -1;
    u_nPFO_neutral = -1;
    u_phi->clear();
    u_sumet->clear();
    incl_mu_pt->clear();
    incl_mu_idpt->clear();
    incl_mu_ptloss->clear();
    incl_mu_eta->clear();
    incl_mu_phi->clear();
    incl_mu_d0sig->clear();
    incl_mu_delta_z0->clear();


    if(m_isMC) {

      tu_pt->clear();
      tu_phi->clear();
      tu_sumet->clear();

      tlep_dressed_pt->clear();
      tlep_dressed_eta->clear();
      tlep_dressed_phi->clear();
      tlep_dressed_e->clear();
      tlep_dressed_pdgId->clear();
      tlep_bare_pt->clear();
      tlep_bare_eta->clear();
      tlep_bare_phi->clear();
      tlep_bare_e->clear();
      tlep_bare_pdgId->clear();
      tlep_born_pt->clear();
      tlep_born_eta->clear();
      tlep_born_phi->clear();
      tlep_born_e->clear();
      tlep_born_pdgId->clear();
      tneutrino_pt->clear();
      tneutrino_eta->clear();
      tneutrino_phi->clear();
      tneutrino_e->clear();
      tneutrino_pdgId->clear();
      tphoton_pt->clear();
      tphoton_eta->clear();
      tphoton_phi->clear();
      tphoton_e->clear();
      tjet_pt->clear();
      tjet_eta->clear();
      tjet_phi->clear();
      tjet_e->clear();
      tparton_pdgId1 = -9999;
      tparton_pdgId2 = -9999;
      tboson_pt = -9999;
      tboson_eta = -9999;
      tboson_phi = -9999;
      tboson_e = -9999;
      tboson_pdgId = -9999;

    }

  };

 public:
  
  TTree *getTree() {
    return t;
  };
  
  void initialise(bool isMC, TTree* tree=NULL) {
    m_isMC = isMC;
    initVec();
    clearVec();
    initialiseTree(tree);
  };

  void finaliseEvent() {
    clearVec();    
  };

};

#endif //MINITREEMAKERCOMMON_H

