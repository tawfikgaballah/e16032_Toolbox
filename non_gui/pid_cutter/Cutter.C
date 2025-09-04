// Author: Yongchi Xiao
// Created: 01/2019

#include"Parameters.hpp"
#include"Selector.hpp"
#include"Peaks.hpp"


using namespace std;

void Cutter(const char* fName) {
	TFile *inroot = new TFile(//Form("../%s", fName),
							  fName, 
							  "READ");

	c->cd();
	c->SetLogz(); 
	h2PID->Add((TH2D*)inroot->Get("h2PIDs"));
	h2PID->RebinX(2);
	h2PID->RebinY(2); 
	h2PID->GetXaxis()->SetRangeUser(9000, 24000);
	h2PID->GetYaxis()->SetRangeUser(9000, 24000);
	h2PID->Draw("colz");

	gPad->AddExec("exe",
				  Form("interactivetools::Selector(%lf)",
					   50.0)); 
}
