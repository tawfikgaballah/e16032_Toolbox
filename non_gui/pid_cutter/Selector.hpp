#ifndef SELECTOR_HPP
#define SELECTOR_HPP

using namespace std;

#include"Parameters.hpp"
#include"Peaks.hpp"

// prepare for plotting
TH2D *h2PID = new TH2D();
TCanvas *c = new TCanvas("c", "", 900, 600);

// prepare to select points
TPolyMarker *marker[NUMNODES] = {};
int markerCnt = 0; 
std::vector<std::pair<double, double> > vecCandidates; 
TCutG *cutg = new TCutG(); 

namespace interactivetools {
	void Selector(double RANGE); 
}

void interactivetools::Selector(double RANGE) {
	if(!gPad) {
		Error("exec", "gPad is null, you are not supposed to run this macro");
        return;
	}

	TObject *select = gPad->GetSelected();
	if(!select) return;
	if(!select->InheritsFrom(TH2D::Class())) {
		gPad->SetUniqueID(0);
		return;
	}

	gPad->GetCanvas()->FeedbackMode(kTRUE);
	int event = gPad->GetEvent();
	int eventX = gPad->GetEventX(); 
	
	// click mouse (left key) to select a candidate
	if(event == 1) {
		double xd = gPad->AbsPixeltoX(gPad->GetEventX()); 
		double yd = gPad->AbsPixeltoY(gPad->GetEventY());
		double px = gPad->PadtoX(xd);
		double py = gPad->PadtoY(yd);
		double maxBinContent = 0; 
		
		// // look around for max point
		// for(double x = px-RANGE;
		// 	x < px+RANGE;
		// 	x += 1) {
		// 	for(double y = py-RANGE;
		// 		y < py+RANGE;
		// 		y += 1) {
		// 		if(h2PID->GetBinContent(h2PID->GetXaxis()->FindBin(x),
		// 								h2PID->GetYaxis()->FindBin(y)) > maxBinContent) {
		// 			maxBinContent = h2PID->GetBinContent(h2PID->GetXaxis()->FindBin(x),
		// 												 h2PID->GetYaxis()->FindBin(y));
		// 			px = x;
		// 			py = y; 
		// 		}
		// 	}
		// }

		
		// make record
		vecCandidates.push_back(make_pair(px, py));

		// place marker on figure
		marker[markerCnt] = new TPolyMarker(1, &px, &py);
		marker[markerCnt]->SetMarkerStyle(20);
		marker[markerCnt]->SetMarkerColor(2);
		marker[markerCnt]->Draw("same"); 

		// output info.
		printf("%d point(s) selected! \n", ++markerCnt); 
	}


	// press "d" to display found (assumed) centroids
	// of peaks
	if(event == 24 && eventX == 100) {
		printf("=========================\n");
		for(int i = 0; i < vecCandidates.size(); i++) {
			printf("Candidate No.%d expected around (%.1lf,%.1lf)\n",
				   i,
				   vecCandidates.at(i).first,
				   vecCandidates.at(i).second); 
		}
	}

	// press "u" to undo last input
	if(event == 24 && eventX == 117) {
		if(vecCandidates.size() > 0) {
			printf("Removing last input...\n");
			vecCandidates.pop_back();
			delete marker[--markerCnt]; 
		}
		else printf("CANNOT DELETE EMPEY VECTOR ELEMENT!\n"); 
	}

	// press "c" to CLEAR all saved candidates
	if(event == 24 && eventX == 99) {
		while(vecCandidates.size() > 0) {
			vecCandidates.pop_back();
			delete marker[--markerCnt]; 
		}
		cutg = new TCutG(); 
		if(vecCandidates.size() == 0) {
			printf("All saved candidates have been removed! \n"); 
		}
	}

	// press "z" to clear output root file
	if(event == 24 && eventX == 122) {
		TFile *outroot = new TFile("pid_cuts.root", "RECREATE");
		outroot->Close();

		printf("Info. saved to root files has been flushed! \n"); 
	}
	
	// press "s" to make and save a cut
	if(event == 24 && eventX == 115) {
		if(!(vecCandidates.size() > 2)) {
			printf("Go back add more points (>3)!\n"); 
		} else {
			printf("Blob ID = \n");
			int blobId = 0; 
			cin >> blobId;
			printf("This cut will be named as blob%d, with %d points on border...\n",
				   blobId,
				   (int)vecCandidates.size()); 
			
			cutg = new TCutG(Form("blob%d", blobId), (int)(vecCandidates.size()+1));
			cutg->SetVarX("I2sTOF");
			cutg->SetVarY("dE");
			cutg->SetTitle("PID cut");
			cutg->SetFillStyle(1000);
			cutg->SetLineColor(kRed);
			cutg->SetLineWidth(2); 
			for(int i = 0; i < vecCandidates.size(); i++) {
				cutg->SetPoint(i,
							   vecCandidates.at(i).first,
							   vecCandidates.at(i).second);
			}
			// make a enclosed area
			cutg->SetPoint(vecCandidates.size(),
						   vecCandidates.at(0).first,
						   vecCandidates.at(0).second); 

			cutg->Draw("");
			TFile *outroot = new TFile("pid_cuts.root", "UPDATE");
			cutg->Write(Form("blob%d", blobId));
			outroot->Close();

			printf("This cut has been saved to pid_cuts.root! \n"); 
		}
		cutg = new TCutG(); 
	}
	
	// // press "f" to FIT all saved candidates
	// if(event == 24 && (eventX == 102)) {
	// 	printf("========== Now fitting... ==========\n");

	// 	for(int i = 0; i < vecCandidates.size(); i++) {
	// 		double xCent = vecCandidates.at(i).first;
	// 		double yCent = vecCandidates.at(i).second;
			
	// 		fpeaks[i] = new TF2(Form("fpeaks%d", i),
	// 							// Gaus2d,
	// 							"bigaus", 
	// 							xCent-10000, xCent+10000,
	// 							yCent-5000, yCent+5000); 
	// 							// 5);
	// 		fpeaks[i]->SetParameter(0, 1e3);
	// 		fpeaks[i]->SetParLimits(0, 1e1, 1e12); 
	// 		// initialize centroids
	// 		fpeaks[i]->SetParameter(1, xCent);
	// 		fpeaks[i]->SetParLimits(1, xCent-1000, xCent+1000);
	// 		fpeaks[i]->SetParameter(3, yCent);
	// 		fpeaks[i]->SetParLimits(3, yCent-1000, yCent+1000);
	// 		// initialize sigmas
	// 		fpeaks[i]->SetParameter(2, 500);
	// 		fpeaks[i]->SetParLimits(2, 100, 2000); 
	// 		fpeaks[i]->SetParameter(4, 500);
	// 		fpeaks[i]->SetParLimits(4, 100, 2000);

	// 		// fit
	// 		fpeaks[i]->SetLineColor(kRed);
	// 		h2PID->Fit(fpeaks[i], "RB0");
	// 		fpeaks[i]->Draw("same"); 
	// 	}
	// }
	
}






#endif
