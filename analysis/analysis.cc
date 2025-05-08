#include "RootInterface.h"
#include "RecoInterface.h"
#include "DRsimInterface.h"
#include "functions.h"

#include "TROOT.h"
#include "TStyle.h"
#include "TH1.h"
#include "TH2.h"
#include "TCanvas.h"
#include "TF1.h"
#include "TPaveStats.h"
#include "TString.h"
#include "TLorentzVector.h"
#include "TGraph.h"
#include "TGraphErrors.h"

#include <iostream>
#include <string>
#include "Riostream.h"

int main(int argc, char* argv[]) {
  TString filename = argv[1];
  float low = std::stof(argv[2]);
  float high = std::stof(argv[3]);
  float en_val = std::stof(argv[4]);
  TString material = argv[5];
  TString particle = argv[6];

  gStyle->SetOptFit(1);

  RootInterface<DRsimInterface::DRsimEventData>* drInterface = new RootInterface<DRsimInterface::DRsimEventData>(std::string(filename)+".root", true);
  drInterface->set("DRsim","DRsimEventData");
  //drInterface->GetChain("DRsim");

  TH1F* tEdep = new TH1F("totEdep",";MeV;Evt",100,low*1000.,high*1000.);
  tEdep->Sumw2(); tEdep->SetLineColor(kRed); tEdep->SetLineWidth(2);
  TH1F* tHit_C = new TH1F("Hit_C",";# of p.e.;Evt",200,0,3000);
  tHit_C->Sumw2(); tHit_C->SetLineColor(kBlue); tHit_C->SetLineWidth(2);
  TH1F* tHit_S = new TH1F("Hit_S",";# of p.e.;Evt",200,0,40000);
  tHit_S->Sumw2(); tHit_S->SetLineColor(kRed); tHit_S->SetLineWidth(2);
  TH1F* tE_C = new TH1F("E_C",";GeV;Evt",100,low,high);
  tE_C->Sumw2(); tE_C->SetLineColor(kBlue); tE_C->SetLineWidth(2);
  TH1F* tE_S = new TH1F("E_S",";GeV;Evt",100,low,high);
  tE_S->Sumw2(); tE_S->SetLineColor(kRed); tE_S->SetLineWidth(2);
  TH1F* tE_Scorr = new TH1F("E_Scorr",";GeV;Evt",100,low,high);
  tE_Scorr->Sumw2(); tE_Scorr->SetLineColor(kRed); tE_Scorr->SetLineWidth(2);
  TH1F* tE_SC = new TH1F("E_SC",";GeV;Evt",100,2.*low,2.*high);
  tE_SC->Sumw2(); tE_SC->SetLineColor(kBlack); tE_SC->SetLineWidth(2);
  TH1F* tE_DR = new TH1F("E_DR",";Evt",100,low,high);
  tE_DR->Sumw2(); tE_DR->SetLineColor(kBlack); tE_DR->SetLineWidth(2);
  TH1F* tE_DRcorr = new TH1F("E_DRcorr",";GeV;Evt",100,low,high);
  tE_DRcorr->Sumw2(); tE_DRcorr->SetLineColor(kBlack); tE_DRcorr->SetLineWidth(2);
  TH1F* tP_leak = new TH1F("Pleak",";MeV;Evt",100,0.,1000.*high);
  tP_leak->Sumw2(); tP_leak->SetLineWidth(2);
  TH1F* tP_leak_nu = new TH1F("Pleak_nu",";MeV;Evt",100,0.,1000.*high);
  tP_leak_nu->Sumw2(); tP_leak_nu->SetLineWidth(2);
  TH1F* tDepth = new TH1F("depth",";m;Evt",70,-1.0,3.0);
  tDepth->Sumw2(); tDepth->SetLineWidth(2);
  TH1F* tCDepth = new TH1F("Cdepth",";m;Evt",70,-1.0,3.0);
  tCDepth->Sumw2(); tCDepth->SetLineWidth(2);

  TH1F* tE_DRcorr_newchi = new TH1F("E_DRcorr_newchi",";GeV;Evt",100,low,high);
  tE_DRcorr_newchi->Sumw2(); tE_DRcorr_newchi->SetLineColor(kBlack); tE_DRcorr_newchi->SetLineWidth(2);

  TH1F* tE_fem_S = new TH1F("E_fem_S",";GeV;Evt",100,low,high);
  tE_fem_S->Sumw2(); tE_fem_S->SetLineColor(kRed); tE_fem_S->SetLineWidth(2);
  TH1F* tE_fem_C = new TH1F("E_fem_C",";GeV;Evt",100,low,high);
  tE_fem_C->Sumw2(); tE_fem_C->SetLineColor(kBlue); tE_fem_C->SetLineWidth(2);
  TH1F* tE_fem_SC = new TH1F("E_fem_SC",";GeV;Evt",100,low*2,high*2);
  tE_fem_SC->Sumw2(); tE_fem_SC->SetLineColor(kBlack); tE_fem_SC->SetLineWidth(2);

  TH1F* tE_pi0_S = new TH1F("E_pi0_S",";GeV;Evt",100,low,high);
  tE_pi0_S->Sumw2(); tE_pi0_S->SetLineColor(kRed); tE_pi0_S->SetLineWidth(2);
  TH1F* tE_pi0_C = new TH1F("E_pi0_C",";GeV;Evt",100,low,high);
  tE_pi0_C->Sumw2(); tE_pi0_C->SetLineColor(kBlue); tE_pi0_C->SetLineWidth(2);
  TH1F* tE_pi0_SC = new TH1F("E_pi0_SC",";GeV;Evt",100,low*2,high*2);
  tE_pi0_SC->Sumw2(); tE_pi0_SC->SetLineColor(kBlack); tE_pi0_SC->SetLineWidth(2);

  TH1F* tPi0_E = new TH1F("Pi0_E",";Fraction;Evt",100, -0.1, 1.3);
  tPi0_E->Sumw2(); tPi0_E->SetLineColor(kRed); tPi0_E->SetLineWidth(2);

  TH1F* tf_EM = new TH1F("f_EM",";Fraction;Evt",100, -0.1, 1.3);
  tf_EM->Sumw2(); tf_EM->SetLineColor(kBlack); tf_EM->SetLineWidth(2);

  TH1F* tP_leak_theta = new TH1F("Pleak_theta",";degree;Evt",180,-180.,180.);
  tP_leak_theta->Sumw2(); tP_leak_theta->SetLineWidth(2); tP_leak_theta->SetStats(0);
  TH1F* tP_leak_phi = new TH1F("Pleak_phi",";degree;Evt",180,-180.,180.);
  tP_leak_phi->Sumw2(); tP_leak_phi->SetLineWidth(2); tP_leak_phi->SetStats(0);

  TH2F* tScvsC = new TH2F("SvsC", ";E_{Scorr};E_{C}", 100, low, high, 100, low, high);
  tScvsC->Sumw2(); tScvsC->SetStats(0);

  TH1F* tT_C = new TH1F("time_C",";ns;p.e.",700,0.,70.);
  tT_C->Sumw2(); tT_C->SetLineColor(kBlue); tT_C->SetLineWidth(2);
  TH1F* tT_S = new TH1F("time_S",";ns;p.e.",700,0.,70.);
  tT_S->Sumw2(); tT_S->SetLineColor(kRed); tT_S->SetLineWidth(2);
  TH1F* tWav_S = new TH1F("wavlen_S",";nm;p.e.",120,300.,900.);
  tWav_S->Sumw2(); tWav_S->SetLineColor(kRed); tWav_S->SetLineWidth(2);
  TH1F* tWav_C = new TH1F("wavlen_C",";nm;p.e.",120,300.,900.);
  tWav_C->Sumw2(); tWav_C->SetLineColor(kBlue); tWav_C->SetLineWidth(2);
  TH1F* tNhit_S = new TH1F("nHits_S",";n",200,0.,200.);
  tNhit_S->Sumw2(); tNhit_S->SetLineColor(kRed); tNhit_S->SetLineWidth(2);
  TH1F* tNhit_C = new TH1F("nHits_C",";n",50,0.,50.);
  tNhit_C->Sumw2(); tNhit_C->SetLineColor(kBlue); tNhit_C->SetLineWidth(2);

  TH2F* t2DDES = new TH2F("2D Depth Scint", "", 70, -1.0, 3.0, 50, low, high); t2DDES->Sumw2(); t2DDES->SetStats(0);
  TH2F* t2DDEC = new TH2F("2D Depth Ceren", "", 70, -1.0, 3.0, 50, low, high); t2DDEC->Sumw2(); t2DDEC->SetStats(0);

  TH2F* t2Dpi0E_C = new TH2F("2D Pi0 E C", "", 100, -0.1, 1.3, 50, low, high); t2Dpi0E_C->Sumw2(); t2Dpi0E_C->SetStats(0);
  TH2F* t2Dpi0E_S = new TH2F("2D Pi0 E S", "", 100, -0.1, 1.3, 50, low, high); t2Dpi0E_S->Sumw2(); t2Dpi0E_S->SetStats(0);

  TH2D* t2DhitC = new TH2D("2D Hit C", "", 420, -0.5, 419.5, 420, -0.5, 419.5); t2DhitC->Sumw2(); t2DhitC->SetStats(0);
  TH2D* t2DhitS = new TH2D("2D Hit S", "", 420, -0.5, 419.5, 420, -0.5, 419.5); t2DhitS->Sumw2(); t2DhitS->SetStats(0);

  std::string filename_var = "/u/user/syjang/scratch/FastSim/results/Variables.csv";
  std::ifstream in;
  std::string mat;
  float fCalibC, fCalibS, Cs, Ss, es, al, mtmax, rl, ch, Cpi;
  float Cthres, Cth, chi, Cpithres;

  float effspeed, attlen, matTmax, radilen;

  in.open(filename_var, std::ios::in);
  while (true) {
    in >> mat >> Cth >> Cs >> Ss >> es >> al >> mtmax >> rl >> ch >> Cpi;
    if (mat == material) {
      fCalibC = Cs;
      fCalibS = Ss;
      Cthres = Cth;
      effspeed = es;
      attlen = al;
      matTmax = mtmax;
      radilen = rl;
      chi = ch;
      Cpithres = Cpi;
    }
    if (!in.good()) break;
  }

  if (particle == "pi") Cthres = Cpithres;

  float hoeC = 0.34, hoeS = 0.83;
  float hoeC_pi0 = 0.3531, hoeS_pi0 = 0.7897;

  std::vector<float> E_Ss,E_Cs,E_Sscorr;

  unsigned int entries = drInterface->entries();
  while (drInterface->numEvt() < entries) {
    if (drInterface->numEvt() % 100 == 0) printf("Analyzing %dth event ...\n", drInterface->numEvt());

    DRsimInterface::DRsimEventData drEvt;
    drInterface->read(drEvt);

    float Edep = 0.;
    int moduleNum = 0;

    float rE_C, rE_S;
    float sE_C, sE_S;
    sE_C = 0.; sE_S = 0.;

    for (auto edepItr = drEvt.Edeps.begin(); edepItr != drEvt.Edeps.end(); ++edepItr) {
      auto edep = *edepItr;
      Edep += edep.Edep;
      moduleNum = edep.ModuleNum;
    }
    tEdep->Fill(Edep);

    TH1F* tT_max = new TH1F("tmax","",600,10.,70.);
    TH1F* tC_max = new TH1F("cmax","",600,10.,70.);

    float Pleak = 0.;
    float Eleak_nu = 0.;
    float Pleak_theta = 0., Pleak_phi = 0.;
    for (auto leak : drEvt.leaks) {
      TLorentzVector leak4vec;
      leak4vec.SetPxPyPzE(leak.px,leak.py,leak.pz,leak.E);
      if ( std::abs(leak.pdgId)==12 || std::abs(leak.pdgId)==14 || std::abs(leak.pdgId)==16 ) {
        Eleak_nu += leak4vec.P();
      } else {
        Pleak += leak4vec.P();
        if (leak4vec.Pz() >= 0) {
          Pleak_theta = TMath::ATan(leak4vec.Py()/leak4vec.Pz())*180/TMath::Pi();
          Pleak_phi   = TMath::ATan(leak4vec.Px()/leak4vec.Pz())*180/TMath::Pi();
        } else {
          Pleak_theta = (leak4vec.Py() >= 0) ? (TMath::ATan(leak4vec.Py()/leak4vec.Pz())*180/TMath::Pi()) + 180 : (TMath::ATan(leak4vec.Py()/leak4vec.Pz())*180/TMath::Pi() - 180);
          Pleak_phi   = (leak4vec.Px() >= 0) ? (TMath::ATan(leak4vec.Px()/leak4vec.Pz())*180/TMath::Pi()) + 180 : (TMath::ATan(leak4vec.Px()/leak4vec.Pz())*180/TMath::Pi() - 180);
        }
        tP_leak_theta->Fill(Pleak_theta);
        tP_leak_phi->Fill(Pleak_phi);
      }
    }
    tP_leak->Fill(Pleak);
    tP_leak_nu->Fill(Eleak_nu);

    float pi0E = 0., pi0_fEM = 0.;

    for (auto pi0 : drEvt.pi0) {
      pi0E += pi0.E;
    }
    pi0_fEM = pi0E / (float(en_val)*1000.);
    tPi0_E->Fill(pi0_fEM);

    int nHitC = 0; int nHitS = 0;
    int sum;

    for (auto tower = drEvt.towers.begin(); tower != drEvt.towers.end(); ++tower) {

      moduleNum = tower->ModuleNum;
      rE_C = 0.;
      rE_S = 0.;

      for (auto sipm = tower->SiPMs.begin(); sipm != tower->SiPMs.end(); ++sipm) {
        int plateNum = sipm->x; int fiberNum = sipm->y; 
        if ( RecoInterface::IsCerenkov(sipm->x,sipm->y) ) {
          tNhit_C->Fill(sipm->count);
          sum = 0;
          for (const auto timepair : sipm->timeStruct) {
            tT_C->Fill(timepair.first.first+0.05,timepair.second);
            tC_max->Fill(timepair.first.first+0.05,timepair.second);
            if (timepair.first.first < Cthres) {
              nHitC += timepair.second;
              sum += timepair.second;
              t2DhitC->Fill(60*(moduleNum%7)+fiberNum, 60*(moduleNum/7)+plateNum, timepair.second);
            }
          }

          for (const auto wavpair : sipm->wavlenSpectrum) {
            tWav_C->Fill(wavpair.first.first,wavpair.second);
          }

          rE_C += (float)sum / fCalibC;

        } else {
          tNhit_S->Fill(sipm->count);
          nHitS += sipm->count;
          rE_S += (float)sipm->count / fCalibS;
          t2DhitS->Fill(60*(moduleNum%7)+fiberNum, 60*(moduleNum/7)+plateNum, sipm->count);
          for (const auto timepair : sipm->timeStruct) {
            tT_S->Fill(timepair.first.first+0.05,timepair.second);
            tT_max->Fill(timepair.first.first+0.05,timepair.second);
          }
          for (const auto wavpair : sipm->wavlenSpectrum) {
            tWav_S->Fill(wavpair.first.first,wavpair.second);
          }
        }
      }
      sE_C += rE_C;
      sE_S += rE_S;
    }

    float T_max = tT_max->GetBinCenter( tT_max->GetMaximumBin() );
    float depth = (matTmax + radilen*(1./effspeed - 1./0.3) - T_max)/(1./effspeed - 1./0.3);

    float C_max = tC_max->GetBinCenter( tC_max->GetMaximumBin() );
    float Cdepth = (17.95 + radilen*(1.76) - C_max)/(1.76);

    float sE_Scorr = sE_S*std::exp((radilen-depth)/attlen);

    delete tT_max;
    delete tC_max;

    //int sum;

    /*if (C_max >= 17.5) {
      for (auto tower = drEvt.towers.begin(); tower != drEvt.towers.end(); ++tower) {
        rE_C = 0;

        for (auto sipm = tower->SiPMs.begin(); sipm != tower->SiPMs.end(); ++sipm) {
          sum = 0;
          int plateNum = sipm->x; int fiberNum = sipm->y; 
          if ( RecoInterface::IsCerenkov(sipm->x,sipm->y) ) {
            for (const auto timepair : sipm->timeStruct) {
              tT_C->Fill(timepair.first.first+0.05,timepair.second);
              if (timepair.first.first < 32.5) {
                sum += timepair.second;
              }
            }
          }
          rE_C += (float)sum / fCalibC;
        }
        sE_C += rE_C;
      }
    } else {
      for (auto tower = drEvt.towers.begin(); tower != drEvt.towers.end(); ++tower) {
        rE_C = 0;

        for (auto sipm = tower->SiPMs.begin(); sipm != tower->SiPMs.end(); ++sipm) {
          sum = 0;
          int plateNum = sipm->x; int fiberNum = sipm->y; 
          if ( RecoInterface::IsCerenkov(sipm->x,sipm->y) ) {
            for (const auto timepair : sipm->timeStruct) {
              //tT_C->Fill(timepair.first.first+0.05,timepair.second);
              if (timepair.first.first < 29.5) {
                sum += timepair.second;
              }
            }
          }
          rE_C += (float)sum / fCalibC;
        }
        sE_C += rE_C;
      }
    }*/
    
    E_Cs.push_back(sE_C);
    E_Ss.push_back(sE_S);
    E_Sscorr.push_back(sE_Scorr);

    tHit_C->Fill(nHitC);
    tHit_S->Fill(nHitS);

    tE_C->Fill(sE_C);
    tE_S->Fill(sE_S);
    tE_Scorr->Fill(sE_Scorr);
    tE_SC->Fill(sE_C + sE_S);

    tScvsC->Fill(sE_Scorr, sE_C);

    tE_DR->Fill(functions::E_DR(sE_C,sE_S,chi));
    tE_DRcorr->Fill(functions::E_DR(sE_C,sE_Scorr,chi));
    tE_DRcorr_newchi->Fill(functions::E_DR(sE_C,sE_Scorr,0.3251));
    tDepth->Fill(depth);
    tCDepth->Fill(Cdepth);

    t2DDES->Fill(depth, sE_S);
    t2DDEC->Fill(Cdepth, sE_C);

    float f_EM = (hoeC - (sE_C/sE_Scorr)*hoeS)/((sE_C/sE_Scorr)*(1-hoeS) - (1-hoeC));
    tf_EM->Fill(f_EM);

    tE_fem_S->Fill(sE_Scorr/(f_EM + (1-f_EM)*hoeS));
    tE_fem_C->Fill(sE_C/(f_EM + (1-f_EM)*hoeC));
    tE_fem_SC->Fill(sE_Scorr/(f_EM + (1-f_EM)*hoeS) + sE_C/(f_EM + (1-f_EM)*hoeC));

    tE_pi0_S->Fill(sE_Scorr/(pi0_fEM + (1-pi0_fEM)*hoeS_pi0));
    tE_pi0_C->Fill(sE_C/(pi0_fEM + (1-pi0_fEM)*hoeC_pi0));
    tE_pi0_SC->Fill(sE_Scorr/(pi0_fEM + (1-pi0_fEM)*hoeS_pi0) + sE_C/(pi0_fEM + (1-pi0_fEM)*hoeC_pi0));

    t2Dpi0E_C->Fill(pi0_fEM, sE_C);
    t2Dpi0E_S->Fill(pi0_fEM, sE_Scorr);
  } // event loop
  //drInterface->close();
  //std::cout << "changed!" << std::endl;

  /*float maxtim = 9999.;
  for (int i=0; i<tT_C->GetNbinsX(); i++) {
    if (maxtim < tT_C->GetBinContent(i+1) && tT_C->GetBinContent(i+1) < tT_C->GetBinContent(i+2)) {
      std::cout << "Minimum C Timing : " << tT_C->GetBinCenter(i+1) << std::endl;
      break;
    }
    maxtim = tT_C->GetBinContent(i+1);
  }*/

  TCanvas* c = new TCanvas("c","");

  c->cd();

  tScvsC->Draw("COLZ"); c->SaveAs(filename+"_2DScorrC.pdf");

  int t2Dscbins = tScvsC->GetNbinsX();
  float tCval[t2Dscbins], tCerr[t2Dscbins];
  float tSval[t2Dscbins], tSerr[t2Dscbins];
  int tSvsCcount = 0;
  int tSvsCgraphN = 0;

  TGraphErrors* tSCgraph = new TGraphErrors();
  
  for (int i=0; i<t2Dscbins; i++) {
    TH1F* tSC_bin = new TH1F("tSCbin","",tScvsC->GetNbinsY(),low,high);
    for (int j=0; j<tScvsC->GetNbinsY(); j++) {
      if (tScvsC->GetBinContent(i+1, j+1) != 0) {
        tSC_bin->Fill(tScvsC->GetYaxis()->GetBinCenter(j+1),tScvsC->GetBinContent(i+1, j+1));
        tSvsCcount += tScvsC->GetBinContent(i+1, j+1);
      }
    }
    if (tSvsCcount != 0) {
      tCval[tSvsCgraphN] = tSC_bin->GetMean();
      tCerr[tSvsCgraphN] = tSC_bin->GetRMS()/sqrt(tSvsCcount);
    //  std::cout << "Bin Num " << i << "  Mean Error : "<< tdepth_bin->GetMean() << " and " << tdepth_bin->GetRMS()/sqrt(tcount) << std::endl;
    } else {
      delete tSC_bin;
      continue;
    }
    tSval[tSvsCgraphN] = tScvsC->GetXaxis()->GetBinCenter(i+1);
    tSerr[tSvsCgraphN] = (high-low)/(100*2);
    tSCgraph->SetPoint(tSvsCgraphN, tSval[tSvsCgraphN], tCval[tSvsCgraphN]);
    tSCgraph->SetPointError(tSvsCgraphN, tSerr[tSvsCgraphN], tCerr[tSvsCgraphN]);
    tSvsCgraphN++;
    tSvsCcount = 0;
    delete tSC_bin;
  }

  TF1 *f0 = new TF1("f0", "x*[0] + [1]");
  tSCgraph->Fit(f0, "MR", "", 16, 20);
  c->cd();
  tSCgraph->Draw("AP");
  tSCgraph->GetXaxis()->SetLimits(low, high);
  tSCgraph->SetMinimum(low);
  tSCgraph->SetMaximum(high);
  tSCgraph->SetTitle(""); 

  c->SaveAs(filename+"_SvsCfit.pdf");

  tEdep->Draw("Hist"); c->SaveAs(filename+"_Edep.pdf");
  tPi0_E->Draw("Hist"); c->SaveAs(filename+"_Pi0_E.pdf");
  tf_EM->Draw("Hist"); c->SaveAs(filename+"_f_EM.pdf");

  c->cd();
  tPi0_E->SetTitle("");
  tPi0_E->Draw("Hist"); c->Update();
  TPaveStats* statsPi0_E = (TPaveStats*)c->GetPrimitive("stats");
  statsPi0_E->SetName("Pi0_E");
  statsPi0_E->SetTextColor(kRed);
  statsPi0_E->SetY1NDC(.5); statsPi0_E->SetY2NDC(.7);
  statsPi0_E->SetX1NDC(.7); statsPi0_E->SetX2NDC(.9);

  tf_EM->Draw("Hist&sames"); c->Update();
  TPaveStats* statsf_EM = (TPaveStats*)c->GetPrimitive("stats");
  statsf_EM->SetName("f_EM");
  statsf_EM->SetTextColor(kBlack);
  statsf_EM->SetY1NDC(.7); statsf_EM->SetY2NDC(.9);
  statsf_EM->SetX1NDC(.7); statsf_EM->SetX2NDC(.9);
  c->SaveAs(filename+"_Pi0_f_EM.pdf");

  c->cd();
  tE_S->SetTitle("");
  tE_S->Draw("Hist"); c->Update();
  TPaveStats* statsE_S = (TPaveStats*)c->GetPrimitive("stats");
  statsE_S->SetName("Scint");
  statsE_S->SetTextColor(kRed);
  statsE_S->SetY1NDC(.6); statsE_S->SetY2NDC(.8);

  tE_C->Draw("Hist&sames"); c->Update();
  TPaveStats* statsE_C = (TPaveStats*)c->GetPrimitive("stats");
  statsE_C->SetName("Cerenkov");
  statsE_C->SetTextColor(kBlue);
  statsE_C->SetY1NDC(.8); statsE_C->SetY2NDC(1.);
  c->SaveAs(filename+"_EcsHist.pdf");

  c->cd();
  tE_Scorr->SetTitle("");
  tE_Scorr->Draw("Hist"); c->Update();
  TPaveStats* statsE_Scorr = (TPaveStats*)c->GetPrimitive("stats");
  statsE_Scorr->SetName("Scint_corr");
  statsE_Scorr->SetTextColor(kRed);
  statsE_Scorr->SetY1NDC(.6); statsE_Scorr->SetY2NDC(.8);

  tE_C->Draw("Hist&sames"); c->Update();
  c->SaveAs(filename+"_EcsCorrHist.pdf");

  TF1* grE_C = new TF1("Cfit","gaus",low,high); grE_C->SetLineColor(kBlue);
  TF1* grE_S = new TF1("Sfit","gaus",low,high); grE_S->SetLineColor(kRed);
  tE_C->SetOption("p"); tE_C->Fit(grE_C,"R+&same");
  tE_S->SetOption("p"); tE_S->Fit(grE_S,"R+&same");

  c->cd();
  tE_S->SetTitle("");
  tE_S->Draw(""); c->Update();
  statsE_S->SetName("Scint");
  statsE_S->SetTextColor(kRed);
  statsE_S->SetX1NDC(.7);
  statsE_S->SetY1NDC(.4); statsE_S->SetY2NDC(.7);

  tE_C->Draw("sames"); c->Update();
  statsE_C->SetName("Cerenkov");
  statsE_C->SetTextColor(kBlue);
  statsE_C->SetX1NDC(.7);
  statsE_C->SetY1NDC(.7); statsE_C->SetY2NDC(1.);

  c->SaveAs(filename+"_Ecs.pdf");

  c->cd();
  tE_fem_S->SetTitle("");
  tE_fem_S->Draw("Hist"); c->Update();
  TPaveStats* statsE_fem_S = (TPaveStats*)c->GetPrimitive("stats");
  statsE_fem_S->SetName("Scint_fem");
  statsE_fem_S->SetTextColor(kRed);
  statsE_fem_S->SetY1NDC(.6); statsE_fem_S->SetY2NDC(.8);

  tE_fem_C->Draw("Hist&sames"); c->Update();
  TPaveStats* statsE_fem_C = (TPaveStats*)c->GetPrimitive("stats");
  statsE_fem_C->SetName("Cerenkov_fem");
  statsE_fem_C->SetTextColor(kBlue);
  statsE_fem_C->SetY1NDC(.8); statsE_fem_C->SetY2NDC(1.);

  c->SaveAs(filename+"_E_fem_hist.pdf");

  TF1* grE_fem_S = new TF1("Sfit_fem","gaus",low,high); grE_fem_S->SetLineColor(kRed);
  TF1* grE_fem_C = new TF1("Cfit_fem","gaus",low,high); grE_fem_C->SetLineColor(kBlue);
  tE_fem_S->SetOption("p"); tE_fem_S->Fit(grE_fem_S,"R+&same");
  tE_fem_C->SetOption("p"); tE_fem_C->Fit(grE_fem_C,"R+&same");

  c->cd();
  tE_fem_S->SetTitle("");
  tE_fem_S->Draw(""); c->Update();
  statsE_fem_S->SetName("Scint_fem");
  statsE_fem_S->SetTextColor(kRed);
  statsE_fem_S->SetY1NDC(.4); statsE_fem_S->SetY2NDC(.7);

  tE_fem_C->Draw("sames"); c->Update();
  statsE_fem_C->SetName("Cerenkov_fem");
  statsE_fem_C->SetTextColor(kBlue);
  statsE_fem_C->SetY1NDC(.7); statsE_fem_C->SetY2NDC(1.);

  c->SaveAs(filename+"_E_fem.pdf");

  c->cd();
  tE_pi0_S->SetTitle("");
  tE_pi0_S->Draw("Hist"); c->Update();
  TPaveStats* statsE_pi0_S = (TPaveStats*)c->GetPrimitive("stats");
  statsE_pi0_S->SetName("Scint_pi0");
  statsE_pi0_S->SetTextColor(kRed);
  statsE_pi0_S->SetY1NDC(.6); statsE_pi0_S->SetY2NDC(.8);

  tE_pi0_C->Draw("Hist&sames"); c->Update();
  TPaveStats* statsE_pi0_C = (TPaveStats*)c->GetPrimitive("stats");
  statsE_pi0_C->SetName("Cerenkov_pi0");
  statsE_pi0_C->SetTextColor(kBlue);
  statsE_pi0_C->SetY1NDC(.8); statsE_pi0_C->SetY2NDC(1.);

  c->SaveAs(filename+"_E_pi0_hist.pdf");

  c->cd();
  tE_pi0_SC->Draw("Hist"); c->Update();
  c->SaveAs(filename+"_E_pi0_SC.pdf");

  c->cd();
  tE_pi0_S->Draw("Hist"); c->Update();
  statsE_pi0_S->SetName("Scint_pi0");
  statsE_pi0_S->SetTextColor(kRed);
  statsE_pi0_S->SetY1NDC(.5); statsE_pi0_S->SetY2NDC(.7);
  statsE_pi0_S->SetX1NDC(.1); statsE_pi0_S->SetX2NDC(.32);

  tE_DRcorr->Draw("Hist&sames"); c->Update();
  TPaveStats* statsE_DRcorr = (TPaveStats*)c->GetPrimitive("stats");
  statsE_DRcorr->SetName("Ecorr_1");
  statsE_DRcorr->SetTextColor(kBlack);
  statsE_DRcorr->SetY1NDC(.7); statsE_DRcorr->SetY2NDC(.9);
  statsE_DRcorr->SetX1NDC(.1); statsE_DRcorr->SetX2NDC(.32);

  c->SaveAs(filename+"_E_pi0_DRcorr_hist.pdf");

  TF1* grE_pi0_S_1 = new TF1("Sfit_pi0_1","gaus",low,high); grE_pi0_S_1->SetLineColor(kRed);
  TF1* grE_DRcorr_1 = new TF1("Efit_DRcorr_1","gaus",low,high); grE_DRcorr_1->SetLineColor(kBlack);
  tE_pi0_S->SetOption("p"); tE_pi0_S->Fit(grE_pi0_S_1,"R+&same");
  tE_DRcorr->SetOption("p"); tE_DRcorr->Fit(grE_DRcorr_1,"R+&same");

  c->cd();  
  tE_pi0_S->SetTitle("");
  tE_pi0_S->Draw(""); c->Update();
  statsE_pi0_S->SetName("Scint_pi0");
  statsE_pi0_S->SetTextColor(kRed);
  statsE_pi0_S->SetY1NDC(.3); statsE_pi0_S->SetY2NDC(.6);
  statsE_pi0_S->SetX1NDC(.1); statsE_pi0_S->SetX2NDC(.35);

  tE_DRcorr->Draw("sames"); c->Update();
  statsE_DRcorr->SetName("Ecorr_1");
  statsE_DRcorr->SetTextColor(kBlack);
  statsE_DRcorr->SetY1NDC(.6); statsE_DRcorr->SetY2NDC(.9);
  statsE_DRcorr->SetX1NDC(.1); statsE_DRcorr->SetX2NDC(.35);
  c->SaveAs(filename+"_E_pi0_DRcorr.pdf");
  
  TF1* grE_pi0_S = new TF1("Sfit_pi0","gaus",low,high); grE_pi0_S->SetLineColor(kRed);
  TF1* grE_pi0_C = new TF1("Cfit_pi0","gaus",low,high); grE_pi0_C->SetLineColor(kBlue);
  tE_pi0_S->SetOption("p"); tE_pi0_S->Fit(grE_pi0_S,"R+&same");
  tE_pi0_C->SetOption("p"); tE_pi0_C->Fit(grE_pi0_C,"R+&same");

  c->cd();
  tE_pi0_S->SetTitle("");
  tE_pi0_S->Draw(""); c->Update();
  statsE_pi0_S->SetName("Scint_pi0");
  statsE_pi0_S->SetTextColor(kRed);
  statsE_pi0_S->SetY1NDC(.4); statsE_pi0_S->SetY2NDC(.7);
  statsE_pi0_S->SetX1NDC(.7); statsE_pi0_S->SetX2NDC(.9);

  tE_pi0_C->Draw("sames"); c->Update();
  statsE_pi0_C->SetName("Cerenkov_pi0");
  statsE_pi0_C->SetTextColor(kBlue);
  statsE_pi0_C->SetY1NDC(.7); statsE_pi0_C->SetY2NDC(1.);
  statsE_pi0_C->SetX1NDC(.7); statsE_pi0_C->SetX2NDC(.9);
  c->SaveAs(filename+"_E_pi0.pdf");

  c->cd();
  tE_SC->Draw("Hist"); c->Update();
  c->SaveAs(filename+"_EsumHist.pdf");
  tE_DR->Draw("Hist"); c->Update();
  c->SaveAs(filename+"_EcorrHist.pdf");
  
  tE_DRcorr->Draw("Hist"); c->Update();
  c->SaveAs(filename+"_EcorrCorrHist.pdf");

  tE_DRcorr_newchi->Draw("Hist"); c->Update();
  c->SaveAs(filename+"_EcorrCorrHist_newchi.pdf");

  TF1* grE_SC = new TF1("S+Cfit","gaus",2.*low,2.*high); grE_SC->SetLineColor(kBlack);
  TF1* grE_DR = new TF1("Efit","gaus",low,high); grE_DR->SetLineColor(kBlack);
  TF1* grE_DR_newchi = new TF1("Efit_newchi","gaus",low,high); grE_DR_newchi->SetLineColor(kBlack);
  tE_SC->SetOption("p"); tE_SC->Fit(grE_SC,"R+&same");
  tE_DRcorr->SetOption("p"); tE_DRcorr->Fit(grE_DR,"R+&same");
  tE_DRcorr_newchi->SetOption("p"); tE_DRcorr_newchi->Fit(grE_DR_newchi,"R+&same");

  tE_SC->Draw(""); c->SaveAs(filename+"_Esum.pdf");
  tE_DRcorr->Draw(""); c->SaveAs(filename+"_EDRcorr.pdf");
  tE_DRcorr_newchi->Draw(""); c->SaveAs(filename+"_EDRcorr_newchi.pdf");

  tDepth->Draw("Hist"); tDepth->GetXaxis()->SetRangeUser(-0.5, 2.5); 
  c->SaveAs(filename+"_depth.pdf");

  tCDepth->Draw("Hist"); tCDepth->GetXaxis()->SetRangeUser(-0.5, 2.5); 
  c->SaveAs(filename+"_Cdepth.pdf");

  c->SetLogy(1);
  tP_leak->Draw("Hist"); c->SaveAs(filename+"_Pleak.pdf");
  tP_leak_nu->Draw("Hist"); c->SaveAs(filename+"_Pleak_nu.pdf");
  c->SetLogy(0);

  tHit_C->Draw("Hist"); c->SaveAs(filename+"_nHitpEventC.pdf");
  tHit_S->Draw("Hist"); c->SaveAs(filename+"_nHitpEventS.pdf"); 

  t2DhitS->Draw("COLZ"); c->SaveAs(filename+"_n2DHitS.pdf");
  t2DhitC->Draw("COLZ"); c->SaveAs(filename+"_n2DHitC.pdf");

  t2Dpi0E_C->Draw("COLZ"); c->SaveAs(filename+"_2Dpi0E_C.pdf");
  t2Dpi0E_S->Draw("COLZ"); c->SaveAs(filename+"_2Dpi0E_S.pdf");

  int t2Dpi0Cbins = t2Dpi0E_C->GetNbinsX();  
  float tpi0val[t2Dpi0Cbins], tpi0err[t2Dpi0Cbins];
  float tpi0Cval[t2Dpi0Cbins], tpi0Cerr[t2Dpi0Cbins];
  int tpi0vsCcount = 0;
  int tpi0vsCgraphN = 0;

  TGraphErrors* tpi0vsCgraph = new TGraphErrors();
  
  for (int i=0; i<t2Dpi0Cbins; i++) {
    TH1F* tpi0vsC_bin = new TH1F("tpi0vsCbin","",t2Dpi0E_C->GetNbinsY(),low,high);
    for (int j=0; j<t2Dpi0E_C->GetNbinsY(); j++) {
      if (t2Dpi0E_C->GetBinContent(i+1, j+1) != 0) {
        tpi0vsC_bin->Fill(t2Dpi0E_C->GetYaxis()->GetBinCenter(j+1),t2Dpi0E_C->GetBinContent(i+1, j+1));
        tpi0vsCcount += t2Dpi0E_C->GetBinContent(i+1, j+1);
      }
    }
    if (tpi0vsCcount != 0) {
      tpi0Cval[tpi0vsCgraphN] = tpi0vsC_bin->GetMean();
      tpi0Cerr[tpi0vsCgraphN] = tpi0vsC_bin->GetRMS()/sqrt(tpi0vsCcount);
    } else {
      delete tpi0vsC_bin;
      continue;
    }
    tpi0val[tpi0vsCgraphN] = t2Dpi0E_C->GetXaxis()->GetBinCenter(i+1);
    tpi0err[tpi0vsCgraphN] = (1.4)/(100*2);

    tpi0vsCgraph->SetPoint(tpi0vsCgraphN, tpi0val[tpi0vsCgraphN], tpi0Cval[tpi0vsCgraphN]);
    tpi0vsCgraph->SetPointError(tpi0vsCgraphN, tpi0err[tpi0vsCgraphN], tpi0Cerr[tpi0vsCgraphN]);
    tpi0vsCgraphN++;
    tpi0vsCcount = 0;
    delete tpi0vsC_bin;
  }

  TF1 *f0_C = new TF1("f0_C", "x*[0] + [1]");
  tpi0vsCgraph->Fit(f0_C, "MR", "", 0.2, 0.6);
  c->cd();
  tpi0vsCgraph->Draw("AP");
  tpi0vsCgraph->GetXaxis()->SetLimits(-0.1, 1.3);
  tpi0vsCgraph->SetMinimum(low);
  tpi0vsCgraph->SetMaximum(high);
  tpi0vsCgraph->SetTitle(""); 

  c->SaveAs(filename+"_pi0vsCfit.pdf"); 

  int t2Dpi0Sbins = t2Dpi0E_S->GetNbinsX();  
  float tpi0val_2[t2Dpi0Sbins], tpi0err_2[t2Dpi0Sbins];
  float tpi0Sval[t2Dpi0Sbins], tpi0Serr[t2Dpi0Sbins];
  int tpi0vsScount = 0;
  int tpi0vsSgraphN = 0;

  TGraphErrors* tpi0vsSgraph = new TGraphErrors();
  
  for (int i=0; i<t2Dpi0Sbins; i++) {
    TH1F* tpi0vsS_bin = new TH1F("tpi0vsSbin","",t2Dpi0E_S->GetNbinsY(),low,high);
    for (int j=0; j<t2Dpi0E_S->GetNbinsY(); j++) {
      if (t2Dpi0E_S->GetBinContent(i+1, j+1) != 0) {
        tpi0vsS_bin->Fill(t2Dpi0E_S->GetYaxis()->GetBinCenter(j+1),t2Dpi0E_S->GetBinContent(i+1, j+1));
        tpi0vsScount += t2Dpi0E_S->GetBinContent(i+1, j+1);
      }
    }
    if (tpi0vsScount != 0) {
      tpi0Sval[tpi0vsSgraphN] = tpi0vsS_bin->GetMean();
      tpi0Serr[tpi0vsSgraphN] = tpi0vsS_bin->GetRMS()/sqrt(tpi0vsScount);
    } else {
      delete tpi0vsS_bin;
      continue;
    }
    tpi0val_2[tpi0vsSgraphN] = t2Dpi0E_S->GetXaxis()->GetBinCenter(i+1);
    tpi0err_2[tpi0vsSgraphN] = (1.4)/(100*2);
    tpi0vsSgraph->SetPoint(tpi0vsSgraphN, tpi0val_2[tpi0vsSgraphN], tpi0Sval[tpi0vsSgraphN]);
    tpi0vsSgraph->SetPointError(tpi0vsSgraphN, tpi0err_2[tpi0vsSgraphN], tpi0Serr[tpi0vsSgraphN]);
    tpi0vsSgraphN++;
    tpi0vsScount = 0;
    delete tpi0vsS_bin;
  }

  TF1 *f0_S = new TF1("f0_S", "x*[0] + [1]");
  tpi0vsSgraph->Fit(f0_S, "MR", "", 0.2, 0.6);
  c->cd();
  tpi0vsSgraph->Draw("AP");
  tpi0vsSgraph->GetXaxis()->SetLimits(-0.1, 1.3);
  tpi0vsSgraph->SetMinimum(low);
  tpi0vsSgraph->SetMaximum(high);
  tpi0vsSgraph->SetTitle(""); 

  c->SaveAs(filename+"_pi0vsSfit.pdf"); 

  TGraph* grSvsC = new TGraph(entries,&(E_Ss[0]),&(E_Cs[0]));
  grSvsC->SetTitle("");
  grSvsC->SetMarkerSize(0.5); grSvsC->SetMarkerStyle(20);
  grSvsC->GetXaxis()->SetLimits(0.,high);
  grSvsC->GetYaxis()->SetRangeUser(0.,high);
  grSvsC->SetMaximum(high);
  grSvsC->SetMinimum(0.);
  grSvsC->Draw("ap");
  c->SaveAs(filename+"_SvsC.pdf");

  TGraph* grScorrvsC = new TGraph(entries,&(E_Sscorr[0]),&(E_Cs[0]));
  grScorrvsC->SetTitle("");
  grScorrvsC->SetMarkerSize(0.5); grScorrvsC->SetMarkerStyle(20);
  grScorrvsC->GetXaxis()->SetLimits(0.,high);
  grScorrvsC->GetXaxis()->SetTitle("E_{S}");
  grScorrvsC->GetYaxis()->SetRangeUser(0.,high);
  grScorrvsC->GetYaxis()->SetTitle("E_{C}");
  grScorrvsC->SetMaximum(high);
  grScorrvsC->SetMinimum(0.);
  grScorrvsC->Draw("ap");
  c->SaveAs(filename+"_ScorrvsC.pdf");

  tT_C->Draw("Hist"); c->SaveAs(filename+"_tC.pdf");
  tT_S->Draw("Hist"); c->SaveAs(filename+"_tS.pdf");
  tWav_C->Draw("Hist"); c->SaveAs(filename+"_wavC.pdf");
  tWav_S->Draw("Hist"); c->SaveAs(filename+"_wavS.pdf");
  tNhit_C->Draw("Hist"); c->SaveAs(filename+"_nhitC.pdf");
  tNhit_S->Draw("Hist"); c->SaveAs(filename+"_nhitS.pdf");

  /*std::string fileout_CSS = "/u/user/syjang/scratch/DRC_generic/results/ele/length";
  std::ofstream ofstream1;

  ofstream1.open(fileout_CSS+"/"+material+"_CSS_Error.csv", std::ios::out | std::ios::app);
  ofstream1 << en_val << "   C    mean    "<<tE_C->GetMean() << "    " << tE_C->GetMeanError() << std::endl;
  ofstream1 << en_val << "   C    sig     "<<tE_C->GetRMS() << "    " << tE_C->GetRMSError() << std::endl;
  ofstream1 << en_val << "   S        mean    "<<tE_S->GetMean() << "    " << tE_S->GetMeanError() << std::endl;
  ofstream1 << en_val << "   S        sig     "<<tE_S->GetRMS() << "    "  << tE_S->GetRMSError() << std::endl;
  //ofstream1 << en_val << "   S    mean    "<<tE_Scorr->GetMean() << "    " << tE_Scorr->GetMeanError() << std::endl;
  //ofstream1 << en_val << "   S    sig     "<<tE_Scorr->GetRMS() << "    "  << tE_Scorr->GetRMSError() << std::endl;
  ofstream1 << en_val << "   Sum      mean    "<<grE_SC->GetParameter(1) << "    " << grE_SC->GetParError(1) << std::endl;
  ofstream1 << en_val << "   Sum      sig     "<<grE_SC->GetParameter(2) << "    " << grE_SC->GetParError(2) << std::endl;
  //ofstream1 << en_val << "   Sum  mean    "<<grE_DR->GetParameter(1) << "    " << grE_DR->GetParError(1) << std::endl;
  //ofstream1 << en_val << "   Sum  sig     "<<grE_DR->GetParameter(2) << "    " << grE_DR->GetParError(2) << std::endl;*/

}
