// Author: Yongchi Xiao
// Date: 04/01/2020
// Gamma Gamma Analyzer with GUI (GGAG)

// UPDATED with ROOT 6.20

#include <TError.h>

#include <TQObject.h>
#include <TGProgressBar.h>
#include <TGFrame.h>
#include <TGMenu.h>
#include <TGNumberEntry.h>
#include <TGStatusBar.h>
#include <RQ_OBJECT.h>
#include <vector>
#include <TGColorSelect.h>
#include <TColor.h>
#include <TApplication.h>
#include <TGClient.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TGButton.h>
#include <TGApplication.h>
#include <TApplication.h>
#include <TGClient.h>
#include <TGFrame.h>
#include <TGMenu.h>
#include <TRootEmbeddedCanvas.h>
#include <TGLabel.h>
#include <TGFileDialog.h>
#include <TFile.h>
#include "TTree.h"
#include "TH1D.h"
#include "TStyle.h"
#include "math.h"
#include <fstream>
#include <iostream>
#include "TROOT.h"
#include "TPaveText.h"

#ifndef ROOT_TGDockableFrame
#include "TGDockableFrame.h"
#endif
#ifndef ROOT_TGDoubleSlider
#include "TGDoubleSlider.h"
#endif
#ifndef ROOT_TGMdiDecorFrame
#include "TGMdiDecorFrame.h"
#endif
#ifndef ROOT_TG3DLine
#include "TG3DLine.h"
#endif
#ifndef ROOT_TGMdiFrame
#include "TGMdiFrame.h"
#endif
#ifndef ROOT_TGMdiMainFrame
#include "TGMdiMainFrame.h"
#endif
#ifndef ROOT_TGMdiMenu
#include "TGMdiMenu.h"
#endif
#ifndef ROOT_TGColorSelect
#include "TGColorSelect.h"
#endif
#ifndef ROOT_TGListBox
#include "TGListBox.h"
#endif
#ifndef ROOT_TGNumberEntry
#include "TGNumberEntry.h"
#endif
#ifndef ROOT_TGScrollBar
#include "TGScrollBar.h"
#endif
#ifndef ROOT_TGComboBox
#include "TGComboBox.h"
#endif
#ifndef ROOT_TGuiBldHintsEditor
#include "TGuiBldHintsEditor.h"
#endif
#ifndef ROOT_TGuiBldNameFrame
#include "TGuiBldNameFrame.h"
#endif
#ifndef ROOT_TGFrame
#include "TGFrame.h"
#endif
#ifndef ROOT_TGMenu
#include "TGMenu.h"
#endif
#ifndef ROOT_TGFileDialog
#include "TGFileDialog.h"
#endif
#ifndef ROOT_TGShutter
#include "TGShutter.h"
#endif
#ifndef ROOT_TGButtonGroup
#include "TGButtonGroup.h"
#endif
#ifndef ROOT_TGCanvas
#include "TGCanvas.h"
#endif
#ifndef ROOT_TGFSContainer
#include "TGFSContainer.h"
#endif
#ifndef ROOT_TGuiBldEditor
#include "TGuiBldEditor.h"
#endif
#ifndef ROOT_TGButton
#include "TGButton.h"
#endif
#ifndef ROOT_TRootContextMenu
#include "TRootContextMenu.h"
#endif
#ifndef ROOT_TGSlider
#include "TGSlider.h"
#endif
#ifndef ROOT_TGFSComboBox
#include "TGFSComboBox.h"
#endif
#ifndef ROOT_TGLabel
#include "TGLabel.h"
#endif
#ifndef ROOT_TGMsgBox
#include "TGMsgBox.h"
#endif
#ifndef ROOT_TRootGuiBuilder
#include "TRootGuiBuilder.h"
#endif
#ifndef ROOT_TGTab
#include "TGTab.h"
#endif
#ifndef ROOT_TGListView
#include "TGListView.h"
#endif
#ifndef ROOT_TGSplitter
#include "TGSplitter.h"
#endif
#ifndef ROOT_TGStatusBar
#include "TGStatusBar.h"
#endif
#ifndef ROOT_TGListTree
#include "TGListTree.h"
#endif
#ifndef ROOT_TGuiBldGeometryFrame
#include "TGuiBldGeometryFrame.h"
#endif
#ifndef ROOT_TGToolTip
#include "TGToolTip.h"
#endif
#ifndef ROOT_TGToolBar
#include "TGToolBar.h"
#endif
#ifndef ROOT_TRootEmbeddedCanvas
#include "TRootEmbeddedCanvas.h"
#endif
#ifndef ROOT_TCanvas
#include "TCanvas.h"
#endif
#ifndef ROOT_TGuiBldDragManager
#include "TGuiBldDragManager.h"
#endif
#ifndef ROOT_TGInputDialog
#include "TGInputDialog.h"
#endif

#include "Riostream.h"

#define PI 3.1415926

namespace efficiencytools {
	double par14039[7] = {-196.0154575, 383.9575499, -312.9024203,
						  135.3245904, -32.8120350, 4.2325952,
						  -0.2272838
	};
	double par14057[7] = {-11.50983194, -7.70484349, 31.55816037,
						  -25.1129315, 8.88693213, -1.49857809,
						  0.09806254
	};
	double par16032[7] = {
		// 1st iteration
		// -1.15159e+01, -7.70589e+00, 3.15581e+01,
		// -2.51128e+01, 8.88700e+00, -1.49855e+00,
		// 9.80767e-02
		
		// 2nd iteration
		// -34.8085, 10.9720, 29.7664,
        // -26.5415, 8.9171, -1.3544,
        // 0.0768

		// 3rd iteration
		-37.0368, 13.0829, 29.3518,
		-26.6339, 8.93422, -1.34816,
		0.0757452
	}; 

	// functions
	double SegaEfficiencyScale(double *x, double *par);
}

namespace generaltools {
	double GetPeakArea(const TF1 *f);
	double GetPeakAreaError(const TF1 *f);
}

double efficiencytools::SegaEfficiencyScale(double *x, double *par) {
	double eff = 0;

	double xx = log(x[0])/log(10.);
	double power = 0;
	for(int i = 0; i < 7; i++) {
		power += pow(xx, i)*par[i]; 
	}

	eff = pow(10, power); 
	eff *= par[7]; 
	
	return eff; 	
}

double generaltools::GetPeakArea(const TF1 *f) {
	double area = f->GetParameter(0)*f->GetParameter(2)*sqrt(2*PI);
    return area;
}

double generaltools::GetPeakAreaError(const TF1 *f) {
    double area  = f->GetParameter(0)*f->GetParameter(2)*sqrt(2*PI);
    double error = area*sqrt(pow(f->GetParError(0)/f->GetParameter(0), 2)
                             +pow(f->GetParError(1)/f->GetParameter(1), 2));
    return error;
}

using namespace std;

class MyMainFrame {
private:
	RQ_OBJECT("MyMainFrame");
	TGMainFrame *fMainFrame2741;
	TGCompositeFrame *fMainFrame1332;
	ULong_t ucolor;
	// Boxes
	TGComboBox *fComboBoxMatrixName;
	// embedded canvas
	TRootEmbeddedCanvas *fRootEmbeddedCanvasProjection;
	Int_t wfRootEmbeddedCanvasProjection;
	TCanvas *c132;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasCoincidence;
	Int_t wfRootEmbeddedCanvasCoincidence;
	TCanvas *c133;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasOverlap;
	Int_t wfRootEmbeddedCanvasOverlap;
	TCanvas *c134;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasCurve;
	Int_t wfRootEmbeddedCanvasCurve;
	TCanvas *c135;
	// status bar
	TGStatusBar *fStatusBarFit;
	TGStatusBar *fStatusBarCoinc;
	TGStatusBar *fStatusBarArea;
	// double sliders
	TGDoubleHSlider *sliderZoom;
	TGDoubleHSlider *sliderZoomCoinc;
	// TGTextButton *fTextButtonZoom;
	TGLabel *fLabelZoom; 
	TGDoubleHSlider *sliderFitRange;
	TGLabel *fLabelFitRange; 
	TGHSlider *sliderCent;
	TGLabel *fLabelCent; 
	TGNumberEntry *rebinProjection;
	TGNumberEntry *rebinCoinc;
	TGHSlider *sliderSubtract;
	TGHSlider *sliderCoinc;
	// number entries
	TGNumberEntry *setSigma;
	// other buttons
	TGTextButton *fTextButtonSaveProj;
	TGTextButton *fTextButtonFit;
	TGTextButton *fTextButtonGate;
	TGTextButton *fTextButtonRecord; 
	TGTextButton *fTextButtonInput; 
	TGTextButton *fTextButtonSaveCoinc;
	TGTextButton *fTextButtonSaveCurve;
	TGTextButton *fTextButtonExit;
	// labels
	TGLabel *fLabelRebin;
	TGLabel *fLabelRebinCoinc;
	TGLabel *fLabelSigma;
	TGLabel *fLabelStatusBarCoinc;
	TGLabel *fLabelArea; 
	// text input
	// TGTextEntry *fTextEntryMatrix; 
	TGTextEntry *fTextEntryProjName; 
	TGTextEntry *fTextEntryProjRootName; 
	TGTextEntry *fTextEntryCoincName; 
	TGTextEntry *fTextEntryCoincRootName; 

	
	// spectroscopy stuff
private:
	TFile *myroot; 
	TH2D *h2Matrix; // the original read in 2-d histogram
	TH1D *h1ProjectionX; // the projection of the 2-d histogram
	TH1D *CiteProjectionHisto(); // redo the projeciton	
	TH1D *h1Gate; // contents gated on the fit peak
	TH1D *CiteGateHisto(); 
	TH1D *h1Bkg; // contents as background
	TH1D *CiteBackgroundHisto();
	TH1D *h1Sub; // contents as (gate - background)
	TH1D *CiteSubtractionHisto();
	TLine *fitLow;
	TLine *fitHigh; 
	TPolyMarker *peakMarker; 
	TPolyMarker *peakMarker2;  // for picking coincident peak
	TF1 *fPeak;
	TLine *gateLow;
	TLine *gateHigh;
	TLine *bkgLow;
	TLine *bkgHigh; 
	TF1 *f1EfficiencyScale;
	TH2D *h2MatrixOut;

	TFile *outroot; 
public:
	MyMainFrame(TFile *);
	virtual ~MyMainFrame();

public: // some basic tools
	TH1D* GateAndProject(const TH2D*,
						 const char*,
						 bool,
						 double, double);
	TH1D* SubtractTH1D(TH1D*,
					   TH1D*,
					   const char*);
					   // const int); 
public: // functions as signals
	void SelectMatrix(); 

	
public:	// functions as slots
	void LoadAndProject(Int_t);
	void DoRebinProjection(Long_t);
	void DoZoom();
	void DoZoomFitRange(); 
	void DoSelectPeak(Int_t);
	void DoSelectCoincPeak(Int_t);
	void DoFit();
	// void DoShowFitResult();
	void DoGate();
	void DoZoomCoinc();
	void DoMoveBackground();
	// void DoRecord();
	// void DoInput();
	void DoSaveProj();
	void DoSaveCoinc();
	void DoSaveCurve(); 
};

MyMainFrame::~MyMainFrame() {
	fMainFrame2741->Cleanup();
	delete fMainFrame2741; 
}

// spectroscopic tools
TH1D* MyMainFrame::CiteProjectionHisto() {	
	TH1D *h1_ = new TH1D();
	h1_->Add(h1ProjectionX); 
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_; 
}

TH1D* MyMainFrame::CiteGateHisto() {
	TH1D *h1_ = new TH1D();
	h1_->Add(h1Gate); // already made
	h1_->SetLineColor(kRed);
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_;
}

TH1D* MyMainFrame::CiteBackgroundHisto() {
	TH1D *h1_ = new TH1D();
	h1_->Add(h1Bkg); // already made
	h1_->SetLineColor(kBlue);
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_;
}


TH1D* MyMainFrame::CiteSubtractionHisto() {
	TH1D *h1_ = new TH1D();
	h1_->Add(h1Sub); // already made
	h1_->SetLineColor(kBlack);
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_; 
}


// some basic tools
TH1D* MyMainFrame::GateAndProject(const TH2D* h2,
								  const char* hName = "hpx_",
								  bool toX = true,
								  double ll = 0,
								  double ul = 3000) {
    TH1D *h1Temp = new TH1D();
	
    if(toX == true) { // projection to X    
		h1Temp = h2->ProjectionX("hX", h2->GetYaxis()->FindBin(ll), h2->GetYaxis()->FindBin(ul));
    } else { // projection to Y
		h1Temp = h2->ProjectionY("hY", h2->GetXaxis()->FindBin(ll), h2->GetXaxis()->FindBin(ul));
    }
    h1Temp->SetName(hName);

    return h1Temp;
}

TH1D* MyMainFrame::SubtractTH1D(TH1D *hTotal, TH1D *hBkg,
								const char* hName = "hSub_") {
								// const int rebin = 1) {
    TH1D *hTemp_ = new TH1D();

	TH1D *hTotal_ = new TH1D();
	hTotal_->Add(hTotal);
	TH1D *hBkg_ = new TH1D();
	hBkg_->Add(hBkg); 
	// hTotal_->Rebin(rebin);
	// hBkg_->Rebin(rebin); 

    hTemp_->Add(hTotal);
    hTemp_->Add(hBkg, -1);
    hTemp_->SetName(hName);

	// TCanvas *c = new TCanvas("c", "", 800, 600);
	// c->cd();
	// hTemp_->Draw("hist");
	// c->Update();
	
    return hTemp_;
}

// FUNCTIONS AS SLOTS
void MyMainFrame::LoadAndProject(Int_t t) {
	// printf("Matrix %s loaded! \n",
	// 	   myroot->GetListOfKeys()->At(t)->GetName());

	// get 2-D matrix
	TH2D *h2Matrix_ = new TH2D();
	myroot->GetObject(myroot->GetListOfKeys()->At(t)->GetName(), h2Matrix_);
	h2Matrix = new TH2D("h2Matrix", "",
						3600, 0, 3600, 
						3600, 0, 3600); 
	h2Matrix->Add(h2Matrix_);
	h2Matrix->GetXaxis()->SetRangeUser(0, 3600);
	h2Matrix->GetYaxis()->SetRangeUser(0, 3600);
	
	
	// make projection to x
	h1ProjectionX = GateAndProject(h2Matrix,
								   "h1ProjectionX",
								   true,
								   0, 3600);

	// plot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto();
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->Draw("hist");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();	
}

void MyMainFrame::DoRebinProjection(Long_t rebin) {
	if((bool)h1ProjectionX) {
		TH1D *h1_ = new TH1D();
		h1_ = CiteProjectionHisto();
		h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
		h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition()); // zoom
		
		// replot
		fRootEmbeddedCanvasProjection->GetCanvas()->cd();
		h1_->Draw("hist");
		fRootEmbeddedCanvasProjection->GetCanvas()->Update();
	}
}


void MyMainFrame::DoZoom() {
	if((bool)h1ProjectionX) {
		fRootEmbeddedCanvasProjection->GetCanvas()->cd();
		TH1D *h1_ = new TH1D();
		h1_ = CiteProjectionHisto();
		h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
		h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition()); // zoom
		h1_->Draw("hist");
		fRootEmbeddedCanvasProjection->GetCanvas()->Update();

		// adjust zoomer for fit range accordingly
		sliderFitRange->SetRange(sliderZoom->GetMinPosition(),
								 sliderZoom->GetMaxPosition());
		sliderFitRange->SetPosition((sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0-50,
									(sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0+50);
		fitLow = new TLine(sliderFitRange->GetMinPosition(), h1_->GetMinimum(),
						   sliderFitRange->GetMinPosition(), h1_->GetMaximum());
		fitHigh = new TLine(sliderFitRange->GetMaxPosition(), h1_->GetMinimum(),
							sliderFitRange->GetMaxPosition(), h1_->GetMaximum());
		fitLow->SetLineColor(kBlack);
		fitHigh->SetLineColor(kBlack);
		
	}
}

void MyMainFrame::DoZoomFitRange() {
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto(); 
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom
	
	fitLow = new TLine(sliderFitRange->GetMinPosition(), h1_->GetMinimum(),
					   sliderFitRange->GetMinPosition(), h1_->GetMaximum());
	fitHigh = new TLine(sliderFitRange->GetMaxPosition(), h1_->GetMinimum(),
						sliderFitRange->GetMaxPosition(), h1_->GetMaximum());
	fitLow->SetLineColor(kBlack);
	fitHigh->SetLineColor(kBlack);

	// refresh and plot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fitLow->Draw("same");
	fitHigh->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();

	
}


void MyMainFrame::DoSelectPeak(Int_t) {
	// adjust range based on zoomed in/out range
	sliderCent->SetRange(sliderZoom->GetMinPosition(),
						 sliderZoom->GetMaxPosition());
		
	// get the histogram
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto(); 
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom
	double px = sliderCent->GetPosition();
	double py = h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition())); 
	py *= 1.02; 

	peakMarker = new TPolyMarker(1, &px, &py);
	peakMarker->SetMarkerStyle(20);
	peakMarker->SetMarkerColor(2);

	// refresh and plot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");	
	peakMarker->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();
}




void MyMainFrame::DoFit() {
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto(); 
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom

	fPeak = new TF1("fPeak", "gaus(0)+pol1(3)",
					sliderFitRange->GetMinPosition(),
					sliderFitRange->GetMaxPosition()); 
	// preparation before fitting
	fPeak->SetParameter(0, h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition())));
	fPeak->SetParLimits(0, 0,
						1.5*h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition()))); 
	fPeak->SetParameter(1, sliderCent->GetPosition());
	fPeak->SetParLimits(1,
						sliderCent->GetPosition()-1.5,
						sliderCent->GetPosition()+1.5);
	fPeak->SetParameter(2, 1.2);
	fPeak->SetParLimits(2, 0.5, sliderCent->GetPosition()*0.5/100/2.35*2);
	// fit and plot
	h1_->Fit("fPeak", "RB0QL");
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fPeak->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();

	// plot scaled efficiency curve
	f1EfficiencyScale->SetParameter(7, generaltools::GetPeakArea(fPeak));
	fRootEmbeddedCanvasCurve->GetCanvas()->cd();
	f1EfficiencyScale->SetTitle(";;");
	f1EfficiencyScale->SetLineColor(kRed);
	f1EfficiencyScale->GetXaxis()->SetNdivisions(108);
	f1EfficiencyScale->GetXaxis()->SetLabelSize(0.065);
	f1EfficiencyScale->GetYaxis()->SetNdivisions(108);
	f1EfficiencyScale->GetYaxis()->SetLabelSize(0.065);
	f1EfficiencyScale->Draw("");
	fRootEmbeddedCanvasCurve->GetCanvas()->Update();

	// update the fit status bar to show centroid
	fStatusBarFit->AddText(Form("%.1lf(%.1lf)",
								fPeak->GetParameter(1), fPeak->GetParameter(2))); 
								// 2.35*fPeak->GetParameter(2)/fPeak->GetParameter(1)*100.0));
	fStatusBarArea->AddText(Form("%.1lf(%.1lf)",
								 generaltools::GetPeakArea(fPeak)/(double)rebinProjection->GetNumber(),
								 generaltools::GetPeakAreaError(fPeak)/(double)rebinProjection->GetNumber())); 
}

// void MyMainFrame::DoShowFitResult() {
// 	; 
// }

void MyMainFrame::DoGate() {
	// adjust the slider to subtract the background
	// sliderSubtract->SetPosition(fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2));
	sliderSubtract->SetRange(1.0*setSigma->GetNumber()*fPeak->GetParameter(2),
							 40); 
	sliderSubtract->SetPosition(1.0*setSigma->GetNumber()*fPeak->GetParameter(2));
	
	if((bool)fPeak && fPeak->GetParameter(1) > 0) {
		gateLow = new TLine(fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
							fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1))*1.1);
	 	gateHigh = new TLine(fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							 fPeak->Eval(fPeak->GetParameter(1) + 8*fPeak->GetParameter(2))*0.5,
							 fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							 fPeak->Eval(fPeak->GetParameter(1))*1.1);
		bkgLow = new TLine(fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						   fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
						   fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						   fPeak->Eval(fPeak->GetParameter(1))*1.1);
		bkgHigh = new TLine(fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
							fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1))*1.1);

		gateLow->SetLineColor(kRed);
		gateHigh->SetLineColor(kRed);
		bkgLow->SetLineColor(kBlue+4);
		bkgHigh->SetLineColor(kBlue+4);

		TH1D *h1_ = new TH1D();
		h1_ = CiteProjectionHisto();
		h1_->Rebin((int)rebinProjection->GetNumber()); 
		h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition());

		// refresh and plot
		fRootEmbeddedCanvasProjection->GetCanvas()->cd();
		h1_->Draw("hist");
		gateLow->Draw("same");
		gateHigh->Draw("same");
		bkgLow->Draw("same");
		bkgHigh->Draw("same");
		fPeak->Draw("same");
		fRootEmbeddedCanvasProjection->GetCanvas()->Update();

		// make subtraction
		h1Gate = new TH1D();
		h1Gate = GateAndProject(h2Matrix,
								"h1Gate",
								false, // project to y-axis
								fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
								fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
		h1Bkg = new TH1D();
		h1Bkg = GateAndProject(h2Matrix,
							   "h1Bkg",
							   false, // project to y-axis
							   fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							   fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
		h1Sub = new TH1D();
		h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 
							 // (int)rebinProjection->GetNumber()); 
		// rebin
		h1Gate->Rebin((int)rebinProjection->GetNumber()); 
		h1Bkg->Rebin((int)rebinProjection->GetNumber());
		h1Sub->Rebin((int)rebinCoinc->GetNumber()); 

		
		TH1D* h1Gate_ = new TH1D();
		h1Gate_ = CiteGateHisto(); 
		TH1D* h1Bkg_ = new TH1D();
		h1Bkg_ = CiteBackgroundHisto();
		TH1D *h1Sub_ = new TH1D();
		h1Sub_ = CiteSubtractionHisto();
		h1Sub_->GetXaxis()->SetRangeUser(sliderCoinc->GetMinPosition(),
										 sliderCoinc->GetMaxPosition());
		// h1Sub_->Rebin((int)rebinCoinc->GetNumber()); 

		// refresh and plot
		// draw gated and background
		fRootEmbeddedCanvasOverlap->GetCanvas()->cd();
		h1Gate_->GetXaxis()->SetRangeUser(10, 3600); 
		h1Bkg_->GetXaxis()->SetRangeUser(10, 3600);
		h1Gate_->Draw("hist");
		h1Bkg_->Draw("samehist");
		fRootEmbeddedCanvasOverlap->GetCanvas()->Update();
		
		// put subtracted into another canvas
		fRootEmbeddedCanvasCoincidence->GetCanvas()->cd();
		h1Sub_->Draw("hist");
		fRootEmbeddedCanvasCoincidence->GetCanvas()->Update(); 

		// compare to expected curve
		TH1D *h1Sub__ = new TH1D();
		h1Sub__ = CiteSubtractionHisto();
		h1Sub__->SetMinimum(0);
		fRootEmbeddedCanvasCurve->GetCanvas()->cd();
		fRootEmbeddedCanvasCurve->GetCanvas()->Clear();
		// f1EfficiencyScale->SetParameter(7, generaltools::GetPeakArea(fPeak));
		f1EfficiencyScale->SetTitle(";;");
		f1EfficiencyScale->Draw("");
		h1Sub__->Draw("samehist");
		fRootEmbeddedCanvasCurve->GetCanvas()->Update(); 

	}
}

void MyMainFrame::DoMoveBackground() {
	// the background moves
	bkgLow = new TLine(sliderSubtract->GetPosition() + fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
					   fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
					   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
					   fPeak->Eval(fPeak->GetParameter(1))*1.1);
	bkgHigh = new TLine(sliderSubtract->GetPosition() + fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
						sliderSubtract->GetPosition() + fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						fPeak->Eval(fPeak->GetParameter(1))*1.1);

	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto();
	h1_->Rebin((int)rebinProjection->GetNumber()); 
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition());

	// plot in projection canvas
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fPeak->Draw("same");
	bkgLow->SetLineColor(kBlue);
	bkgHigh->SetLineColor(kBlue);
	gateLow->Draw("same");
	gateHigh->Draw("same");
	bkgLow->Draw("same");
	bkgHigh->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();
		
	// redo the subtraction
	h1Gate = new TH1D();
	h1Gate = GateAndProject(h2Matrix,
							"h1Gate",
							false, // project to y-axis
							fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	h1Bkg = new TH1D();
	h1Bkg = GateAndProject(h2Matrix,
						   "h1Bkg",
						   false, // project to y-axis
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	h1Sub = new TH1D();
	h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 
						 // (int)rebinProjection->GetNumber()); // *(int)rebinCoinc->GetNumber());
	// rebin
	h1Gate->Rebin((int)rebinProjection->GetNumber()); 
	h1Bkg->Rebin((int)rebinProjection->GetNumber());
	h1Sub->Rebin((int)rebinCoinc->GetNumber()); 
	
	TH1D* h1Gate_ = new TH1D();
	h1Gate_ = CiteGateHisto(); 
	TH1D* h1Bkg_ = new TH1D();
	h1Bkg_ = CiteBackgroundHisto();
	TH1D *h1Sub_ = new TH1D();
	h1Sub_ = CiteSubtractionHisto();
	// h1Sub_->Rebin((int)rebinCoinc->GetNumber()); 

		
	// plot in overlap canvas		
	fRootEmbeddedCanvasOverlap->GetCanvas()->cd();
	h1Gate_->GetXaxis()->SetRangeUser(10, 3600); 
	h1Bkg_->GetXaxis()->SetRangeUser(10, 3600);
	h1Gate_->Draw("hist");
	h1Bkg_->Draw("samehist"); 
	fRootEmbeddedCanvasOverlap->GetCanvas()->Update();

	// plot in coincidence canvas
	fRootEmbeddedCanvasCoincidence->GetCanvas()->cd();
	h1Sub_->GetXaxis()->SetRangeUser(sliderZoomCoinc->GetMinPosition(),
									 sliderZoomCoinc->GetMaxPosition());
	h1Sub_->Draw("hist");
	fRootEmbeddedCanvasCoincidence->GetCanvas()->Update();

	// compare to expected curve
	TH1D *h1Sub__ = h1Sub;
	h1Sub__->SetMinimum(0);
	h1Sub__ = CiteSubtractionHisto(); 
	fRootEmbeddedCanvasCurve->GetCanvas()->cd();
	fRootEmbeddedCanvasCurve->GetCanvas()->Clear();
	// f1EfficiencyScale->SetParameter(7, generaltools::GetPeakArea(fPeak));
	f1EfficiencyScale->Draw("");
	h1Sub__->Draw("samehist");
	fRootEmbeddedCanvasCurve->GetCanvas()->Update(); 

}

void MyMainFrame::DoZoomCoinc() {
	// redo the subtraction
	// gate
	h1Gate = new TH1D();
	h1Gate = GateAndProject(h2Matrix,
							"h1Gate",
							false, // project to y-axis
							fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));	
	// background
	h1Bkg = new TH1D();
	h1Bkg = GateAndProject(h2Matrix,
						   "h1Bkg",
						   false, // project to y-axis
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	// subtraction
	h1Sub = new TH1D();
	h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 

	// rebin
	h1Gate->Rebin((int)rebinProjection->GetNumber()); 
	h1Bkg->Rebin((int)rebinProjection->GetNumber());
	h1Sub->Rebin((int)rebinCoinc->GetNumber()); 

	TH1D *h1Sub_ = new TH1D();
	h1Sub_ = CiteSubtractionHisto();
	h1Sub_->GetXaxis()->SetRangeUser(sliderZoomCoinc->GetMinPosition(),
									 sliderZoomCoinc->GetMaxPosition());		
	// h1Sub_->Rebin((int)rebinCoinc->GetNumber()); 
		
	// refresh and plot
	// coincidence canvas
	fRootEmbeddedCanvasCoincidence->GetCanvas()->cd();
	h1Sub_->Draw("hist");
	fRootEmbeddedCanvasCoincidence->GetCanvas()->Update();

	// refresh and plot
	// overall canvas
	TH1D *h1Sub__ = new TH1D();
	h1Sub__ = CiteSubtractionHisto(); 
	// h1Sub__->GetXaxis()->SetRangeUser(sliderZoomCoinc->GetMinPosition(),
	// 								  sliderZoomCoinc->GetMaxPosition());		
	h1Sub__->SetMinimum(0);
		
	fRootEmbeddedCanvasCurve->GetCanvas()->cd();
	f1EfficiencyScale->GetXaxis()->SetRangeUser(sliderZoomCoinc->GetMinPosition(),
												sliderZoomCoinc->GetMaxPosition()); 
	f1EfficiencyScale->Draw("");
	h1Sub__->Draw("samehist");
	fRootEmbeddedCanvasCurve->GetCanvas()->Update();

}

void MyMainFrame::DoSelectCoincPeak(Int_t) {
	sliderCoinc->SetRange(sliderZoomCoinc->GetMinPosition(),
						  sliderZoomCoinc->GetMaxPosition()); 
	
	// redo the subtraction
	// gate
	h1Gate = new TH1D();
	h1Gate = GateAndProject(h2Matrix,
							"h1Gate",
							false, // project to y-axis
							fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));	
	// background
	h1Bkg = new TH1D();
	h1Bkg = GateAndProject(h2Matrix,
						   "h1Bkg",
						   false, // project to y-axis
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	// subtraction
	h1Sub = new TH1D();
	h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 
						 // (int)rebinProjection->GetNumber()); 
	// rebin
	h1Gate->Rebin((int)rebinProjection->GetNumber()); 
	h1Bkg->Rebin((int)rebinProjection->GetNumber());
	h1Sub->Rebin((int)rebinCoinc->GetNumber()); 

	TH1D *h1Sub_ = new TH1D();
	h1Sub_ = CiteSubtractionHisto();
	h1Sub_->GetXaxis()->SetRangeUser(sliderZoomCoinc->GetMinPosition(),
									 sliderZoomCoinc->GetMaxPosition());		
	// h1Sub_->Rebin((int)rebinCoinc->GetNumber()); 
	
	// marker for the coincident peak	
	double px = sliderCoinc->GetPosition();
	double py = h1Sub_->GetBinContent(h1Sub_->GetXaxis()->FindBin(sliderCoinc->GetPosition())); 
	peakMarker2 = new TPolyMarker(1, &px, &py);
	peakMarker2->SetMarkerStyle(23);
	peakMarker2->SetMarkerColor(4);

	// refresh and plot
	// concidence canvas
	fRootEmbeddedCanvasCoincidence->GetCanvas()->cd();
	h1Sub_->Draw("hist");
	peakMarker2->Draw("same");
	fRootEmbeddedCanvasCoincidence->GetCanvas()->Update();

	// update the status bar
	fStatusBarCoinc->AddText(Form("%d", sliderCoinc->GetPosition())); 

}

// output functions @TEMP
void MyMainFrame::DoSaveProj() {
	TH1D *h1_ = new TH1D();
	h1_->Add(CiteProjectionHisto());
	outroot = new TFile(fTextEntryProjRootName->GetText(), "UPDATE");
	h1_->SetName(fTextEntryProjName->GetText()); 
	h1_->Write(fTextEntryProjName->GetText());
	outroot->Close(); 
}
void MyMainFrame::DoSaveCoinc() {
	// redo the subtraction
	// gate
	h1Gate = new TH1D();
	h1Gate = GateAndProject(h2Matrix,
							"h1Gate",
							false, // project to y-axis
							fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));	
	// background
	h1Bkg = new TH1D();
	h1Bkg = GateAndProject(h2Matrix,
						   "h1Bkg",
						   false, // project to y-axis
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	// subtraction
	h1Sub = new TH1D();
	h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 
						 // (int)rebinProjection->GetNumber()); 
	// rebin
	h1Gate->Rebin((int)rebinProjection->GetNumber()); 
	h1Bkg->Rebin((int)rebinProjection->GetNumber());
	// h1Sub->Rebin((int)rebinCoinc->GetNumber()); 

	TH1D *h1Sub_ = new TH1D();
	h1Sub_ = CiteSubtractionHisto();

	outroot = new TFile(fTextEntryCoincRootName->GetText(), "UPDATE");
	h1Sub_->SetName(Form("h1GateOn_%d", (int)fPeak->GetParameter(1))); 
	h1Sub_->Write(Form("%s%d",
					fTextEntryCoincName->GetText(),
					(int)fPeak->GetParameter(1)));
	outroot->Close();

	printf("Coincidence @ %.1lf keV saved! \n",
		   fPeak->GetParameter(1)); 
	
}
void MyMainFrame::DoSaveCurve() {
	outroot = new TFile(fTextEntryCoincRootName->GetText(), "UPDATE");
	TF1 *f1_ = f1EfficiencyScale; 
	f1_->Write(Form("f1Eff%d", (int)fPeak->GetParameter(1)));
	outroot->Close();

	// // TEST
	// TCanvas *cTemp = new TCanvas();
	// cTemp->cd();
	// f1EfficiencyScale->Draw("");
	// cTemp->Update();
}


// void MyMainFrame::DoRecord() {
// 	// printf("Name of the output matrix: %s \n",
// 	// 	   fTextEntryMatrix->GetText()); 
	
// 	if(strlen(fTextEntryMatrix->GetText()) != 0) {
// 		h2MatrixOut = new TH2D(fTextEntryMatrix->GetText(), 
// 							   "",
// 							   1200, 0, 3600,
// 							   1200, 0, 3600);
// 	} else {
// 		printf("A non-empty title is needed! \n"); 
// 	}
// }

// void MyMainFrame::DoInput() {
// 	if(h2MatrixOut != NULL) {
// 		// printf("Now filling coincidence...\n"); 
// 		h2MatrixOut->SetBinContent(h2MatrixOut->GetXaxis()->FindBin(fPeak->GetParameter(1)),
// 								   h2MatrixOut->GetYaxis()->FindBin(sliderCoinc->GetPosition()),
// 								   1); 
// 	}
// }

// void MyMainFrame::DoSave() {
// 	if(h2MatrixOut != NULL) {
// 		TFile *outroot = new TFile("GGAG_out.root",
// 								   "UPDATE");
// 		h2MatrixOut->Write();
// 		outroot->Close(); 
// 	}
// }

MyMainFrame::MyMainFrame(TFile *inroot) {
	// constructor function
	myroot = inroot; 

	// initialize efficiency curve
	f1EfficiencyScale = new TF1("f1EfficiencyScale",
								efficiencytools::SegaEfficiencyScale,
								0, 3600,
								8);
	for(int i = 0; i < 8; i++) {
		if(i < 7) {
			f1EfficiencyScale->SetParameter(i, efficiencytools::par16032[i]); 
		} else {;}
	}
	
	// main frame
	fMainFrame2741 = new TGMainFrame(gClient->GetRoot(),
									 10, 10,
									 kMainFrame | kVerticalFrame |
									 kLHintsExpandX | kLHintsExpandY);
	fMainFrame2741->SetName("fMainFrame2741");
	fMainFrame2741->SetLayoutBroken(kTRUE);
	fMainFrame2741->Resize(1000, 800);
	
	// composite frame
	fMainFrame1332 = new TGCompositeFrame(fMainFrame2741,
										  1000, 800, 
										  kVerticalFrame | kLHintsExpandX | kLHintsExpandY );
	fMainFrame1332->SetName("fMainFrame1332");
	fMainFrame1332->SetLayoutBroken(kTRUE);

	gClient->GetColorByName("#ffffff",ucolor);

	// Boxes
	// combo box
	fComboBoxMatrixName = new TGComboBox(fMainFrame1332,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxMatrixName->SetName("fComboBoxMatrixName");

	int total = 0;
	TKey *key;
	TIter next((TList *)inroot->GetListOfKeys());
	while ((bool)(key = (TKey *)next())) {
		TClass *cl = gROOT->GetClass(key->GetClassName());
		if(cl->InheritsFrom("TH2D")) {
			TH2D *h = (TH2D*)key->ReadObj();
			printf("Matrix found: %s \n", h->GetName()); 
			fComboBoxMatrixName->AddEntry(h->GetName(), total++); 
		}
	}
	// for(int i = 0; i < inroot->GetNKeys(); i++) {
	// 	fComboBoxMatrixName->AddEntry(inroot->GetListOfKeys()->At(i)->GetName(),0);
	// }
	// fComboBoxMatrixName->AddEntry(inroot->GetListOfKeys()->At(1)->GetName(),1);
	// fComboBoxMatrixName->AddEntry(inroot->GetListOfKeys()->At(2)->GetName(),2);
	// fComboBoxMatrixName->AddEntry("Entry 4 ",3);
	// fComboBoxMatrixName->AddEntry("Entry 5 ",4);
	// fComboBoxMatrixName->AddEntry("Entry 6 ",5);
	// fComboBoxMatrixName->AddEntry("Entry 7 ",6);
	fComboBoxMatrixName->Resize(88,25);
	fComboBoxMatrixName->Select(-1);
	fMainFrame1332->AddFrame(fComboBoxMatrixName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxMatrixName->MoveResize(8,10,155,27);
	// activate
	fComboBoxMatrixName->Connect("Selected(Int_t)", "MyMainFrame", this, "LoadAndProject(Int_t)"); 

	// [Rebin Projection]
	rebinProjection = new TGNumberEntry(fMainFrame1332, 0, 4, 990,
										TGNumberFormat::kNESInteger,
										TGNumberFormat::kNEANonNegative,
										TGNumberFormat::kNELLimitMinMax,
										1, 6); 
	rebinProjection->SetName("rebinProjection");
	rebinProjection->SetIntNumber(1); 
	fMainFrame1332->AddFrame(rebinProjection, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	rebinProjection->MoveResize(8,40,45,27);
	rebinProjection->Connect("ValueSet(Long_t)", "MyMainFrame", this, "DoRebinProjection(Long_t)"); 
	// label
	fLabelRebin = new TGLabel(fMainFrame1332,"Rebin");
	fLabelRebin->SetTextJustify(36);
	fLabelRebin->SetMargins(0,0,0,0);
	fLabelRebin->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelRebin, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelRebin->MoveResize(56,40,40,27);

	// Save the initial projection 
	// set the name of the spectrum
	fTextEntryProjName = new TGTextEntry(fMainFrame1332, "ProjName", -1); 
	fTextEntryProjName->SetMaxLength(4096);
	fTextEntryProjName->SetAlignment(kTextLeft);
	fTextEntryProjName->SetText("h1Proj_N_");
	fMainFrame1332->AddFrame(fTextEntryProjName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryProjName->MoveResize(8, 70, 155, 27); 
	// set the name of the root file
	fTextEntryProjRootName = new TGTextEntry(fMainFrame1332, "ProjRootName", -1); 
	fTextEntryProjRootName->SetMaxLength(4096);
	fTextEntryProjRootName->SetAlignment(kTextLeft);
	fTextEntryProjRootName->SetText("Projection_N.root");
	fMainFrame1332->AddFrame(fTextEntryProjRootName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryProjRootName->MoveResize(8, 100, 155, 27); 
	// [Save] coincidence spectrum
	fTextButtonSaveProj = new TGTextButton(fMainFrame1332,"Save Projection",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonSaveProj->SetTextJustify(36);
	fTextButtonSaveProj->SetMargins(0,0,0,0);
	fTextButtonSaveProj->SetWrapLength(-1);
	fTextButtonSaveProj->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonSaveProj, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonSaveProj->MoveResize(8,130,155,27);
	fTextButtonSaveProj->Connect("Clicked()", "MyMainFrame", this, "DoSaveProj()"); 

	
	// Embedded canvas
	// [Unconditional Projection]
	fRootEmbeddedCanvasProjection = new TRootEmbeddedCanvas(0,fMainFrame1332,
															//504,102,
															800, 200, 
															kSunkenFrame);
	fRootEmbeddedCanvasProjection->SetName("fRootEmbeddedCanvasProjection");
	Int_t wfRootEmbeddedCanvasProjection = fRootEmbeddedCanvasProjection->GetCanvasWindowId();
	TCanvas *c132 = new TCanvas("c132", 10, 10, wfRootEmbeddedCanvasProjection);
	fRootEmbeddedCanvasProjection->AdoptCanvas(c132);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasProjection, new TGLayoutHints(//kLHintsLeft | kLHintsTop |
																			  kLHintsExpandX | kLHintsExpandY,
																			  2,2,2,2));
	fRootEmbeddedCanvasProjection->MoveResize(104,8,504,102);// original
	fRootEmbeddedCanvasProjection->MoveResize(170,8,800,200);

	gClient->GetColorByName("#e8e8e8",ucolor);

	// Sliders
	// zoom
	sliderZoom = new TGDoubleHSlider(fMainFrame1332,504,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
	sliderZoom->SetName("sliderZoom");
	sliderZoom->SetRange(0, 3600);
	sliderZoom->SetPosition(10, 210); 
	fMainFrame1332->AddFrame(sliderZoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderZoom->MoveResize(170,210,800,25);
	sliderZoom->Connect("PositionChanged()", "MyMainFrame", this, "DoZoom()"); 
	// label
	fLabelZoom = new TGLabel(fMainFrame1332,"Zoom");
	fLabelZoom->SetTextJustify(36);
	fLabelZoom->SetMargins(0,0,0,0);
	fLabelZoom->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelZoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelZoom->MoveResize(8,210,160,24);
	// // Button [Zoom]
	// fTextButtonZoom = new TGTextButton(fMainFrame1332,"Zoom",-1,
	// 								   TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	// fTextButtonZoom->SetTextJustify(36);
	// fTextButtonZoom->SetMargins(0,0,0,0);
	// fTextButtonZoom->SetWrapLength(-1);
	// fTextButtonZoom->Resize(88,27);
	// fMainFrame1332->AddFrame(fTextButtonZoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	// fTextButtonZoom->MoveResize(8,210,130,24);
	// // fTextButtonZoom->Connect("Clicked()", "MyMainFrame", this, "DoZoom()"); 

	// fit range selector
	sliderFitRange = new TGDoubleHSlider(fMainFrame1332,600,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
	sliderFitRange->SetName("sliderFitRange");
	sliderFitRange->SetRange(0, 3600); // +/- 50 keV around the expected centroid
	sliderFitRange->SetPosition(0, 3600); 
	fMainFrame1332->AddFrame(sliderFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderFitRange->MoveResize(170,235,800,25);
	sliderFitRange->Connect("PositionChanged()", "MyMainFrame", this, "DoZoomFitRange()"); 
	// label
	fLabelFitRange = new TGLabel(fMainFrame1332,"Fit Range");
	fLabelFitRange->SetTextJustify(36);
	fLabelFitRange->SetMargins(0,0,0,0);
	fLabelFitRange->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelFitRange->MoveResize(8,235,160,24);

	// peak centroid selector
	sliderCent = new TGHSlider(fMainFrame1332,504,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
	sliderCent->SetName("sliderCent");
	sliderCent->SetRange(0, 3600);
	sliderCent->SetPosition(10);
	fMainFrame1332->AddFrame(sliderCent, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderCent->MoveResize(170,260,390,25);
	sliderCent->Connect("PositionChanged(Int_t)", "MyMainFrame", this, "DoSelectPeak(Int_t)"); 
	// slider to pick peak in coincidence
	sliderCoinc = new TGHSlider(fMainFrame1332,504,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
	sliderCoinc->SetName("sliderCoinc");
	sliderCoinc->SetRange(0, 3600);
	sliderCoinc->SetPosition(10);
	fMainFrame1332->AddFrame(sliderCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderCoinc->MoveResize(580,260,390,25);
	// sliderCoinc->MoveResize(580,260,370,25);
	sliderCoinc->Connect("PositionChanged(Int_t)", "MyMainFrame", this, "DoSelectCoincPeak(Int_t)"); 

	// Buttons
	// [Fit]
	fTextButtonFit = new TGTextButton(fMainFrame1332,"Fit",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonFit->SetTextJustify(36);
	fTextButtonFit->SetMargins(0,0,0,0);
	fTextButtonFit->SetWrapLength(-1);
	fTextButtonFit->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonFit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonFit->MoveResize(8,260,30,27);
	fTextButtonFit->Connect("Clicked()", "MyMainFrame", this, "DoFit()"); 
	// status bar for fit centroid
	fStatusBarFit = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarFit->SetName("Fit Centroid");
	fStatusBarFit->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarFit, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarFit->MoveResize(50, 260, 110, 25); 
	// label
	fLabelArea = new TGLabel(fMainFrame1332,"Area");
	fLabelArea->SetTextJustify(36);
	fLabelArea->SetMargins(0,0,0,0);
	fLabelArea->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelArea, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelArea->MoveResize(8,290,30,27);
	// Status bar for the area of the fit peak
	fStatusBarArea = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarArea->SetName("Area");
	fStatusBarArea->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarArea, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarArea->MoveResize(50, 290, 110, 25); 

	
	// Status bar
	// Status bar for coincident peaks
	fStatusBarCoinc = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarCoinc->SetName("Fit Centroid");
	fStatusBarCoinc->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarCoinc, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarCoinc->MoveResize(90, 413, 70, 25); 
	// label
	fLabelStatusBarCoinc = new TGLabel(fMainFrame1332,"Coincidence");
	fLabelStatusBarCoinc->SetTextJustify(36);
	fLabelStatusBarCoinc->SetMargins(0,0,0,0);
	fLabelStatusBarCoinc->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelStatusBarCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelStatusBarCoinc->MoveResize(8,413,80,25);

	
	// some cells and labels
	// [Rebin Coincidence]
	rebinCoinc = new TGNumberEntry(fMainFrame1332, 0, 4, 990, // (Double_t) 0,3,-1,(TGNumberFormat::EStyle) 5);
								   TGNumberFormat::kNESInteger,
								   TGNumberFormat::kNEANonNegative,
								   TGNumberFormat::kNELLimitMinMax,
								   1, 8); 								   
	rebinCoinc->SetName("rebinCoinc");
	rebinCoinc->SetIntNumber(4);
	fMainFrame1332->AddFrame(rebinCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	rebinCoinc->MoveResize(8,348,45,27);
	// label
	fLabelRebinCoinc = new TGLabel(fMainFrame1332,"Rebin Coinc.");
	fLabelRebinCoinc->SetTextJustify(36);
	fLabelRebinCoinc->SetMargins(0,0,0,0);
	fLabelRebinCoinc->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelRebinCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelRebinCoinc->MoveResize(56,348,80,27);
	// [Set Sigma]
	setSigma = new TGNumberEntry(fMainFrame1332, 0, 4, 990, // (Double_t) 0,3,-1,(TGNumberFormat::EStyle) 5);
								 TGNumberFormat::kNESInteger,
								 TGNumberFormat::kNEANonNegative,
								 TGNumberFormat::kNELLimitMinMax,
								 1, 6); 								   								 
	setSigma->SetName("setSigma");
	fMainFrame1332->AddFrame(setSigma, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	setSigma->MoveResize(8,383,45,25);
	setSigma->SetIntNumber(4);
	// setSigma->Connect("ValueSet(Long_t)", "MyMainFrame", this, "DoGate()"); 
	// label
	fLabelSigma = new TGLabel(fMainFrame1332,"Sigma");
	fLabelSigma->SetTextJustify(36);
	fLabelSigma->SetMargins(0,0,0,0);
	fLabelSigma->SetWrapLength(-1);
	fLabelSigma->MoveResize(56,383,40,27);

	// [Gate]
	fTextButtonGate = new TGTextButton(fMainFrame1332,"Gate",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonGate->SetTextJustify(36);
	fTextButtonGate->SetMargins(0,0,0,0);
	fTextButtonGate->SetWrapLength(-1);
	fTextButtonGate->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonGate, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonGate->MoveResize(8,443,155,27);
	fTextButtonGate->Connect("Clicked()", "MyMainFrame", this, "DoGate()"); 

	// [After subtraction]
	fRootEmbeddedCanvasCoincidence = new TRootEmbeddedCanvas(0,fMainFrame1332,248,102,kSunkenFrame);
	fRootEmbeddedCanvasCoincidence->SetName("fRootEmbeddedCanvasCoincidence");
	wfRootEmbeddedCanvasCoincidence = fRootEmbeddedCanvasCoincidence->GetCanvasWindowId();
	c133 = new TCanvas("c133", 10, 10, wfRootEmbeddedCanvasCoincidence);
	fRootEmbeddedCanvasCoincidence->AdoptCanvas(c133);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasCoincidence, new TGLayoutHints(kLHintsLeft | kLHintsTop
																			   | kLHintsExpandX | kLHintsExpandY,
																			   2,2,2,2));
	fRootEmbeddedCanvasCoincidence->MoveResize(580,295,390,175);
	// [Gated vs. Background]
   	fRootEmbeddedCanvasOverlap = new TRootEmbeddedCanvas(0,fMainFrame1332,248,102,kSunkenFrame);
	fRootEmbeddedCanvasOverlap->SetName("fRootEmbeddedCanvasOverlap");
	Int_t wfRootEmbeddedCanvasOverlap = fRootEmbeddedCanvasOverlap->GetCanvasWindowId();
	TCanvas *c134 = new TCanvas("c134", 10, 10, wfRootEmbeddedCanvasOverlap);
	fRootEmbeddedCanvasOverlap->AdoptCanvas(c134);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasOverlap, new TGLayoutHints(kLHintsLeft | kLHintsTop
																		   | kLHintsExpandX | kLHintsExpandY,
																		   2,2,2,2));
	fRootEmbeddedCanvasOverlap->MoveResize(170,295,390,175);
	
	// [==|===|==] Slider for coincidence spectrum
	sliderZoomCoinc = new TGDoubleHSlider(fMainFrame1332,504,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
	sliderZoomCoinc->SetName("sliderZoomCoinc");
	sliderZoomCoinc->SetRange(0, 3600);
	sliderZoomCoinc->SetPosition(0, 3600); 
	fMainFrame1332->AddFrame(sliderZoomCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderZoomCoinc->MoveResize(580,470,390,25);
	sliderZoomCoinc->Connect("PositionChanged()", "MyMainFrame", this, "DoZoomCoinc()"); 
	// [==|===] Slider to move background
	sliderSubtract = new TGHSlider(fMainFrame1332,504,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
	sliderSubtract->SetName("sliderSubtract");
	sliderSubtract->SetRange(0.0, 40); // move the background
	sliderSubtract->SetPosition(0);
	fMainFrame1332->AddFrame(sliderSubtract, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderSubtract->MoveResize(170,470,390,25);
	sliderSubtract->Connect("PositionChanged(Int_t)", "MyMainFrame", this, "DoMoveBackground()"); 
	
	// embedded canvas - overall 
	fRootEmbeddedCanvasCurve = new TRootEmbeddedCanvas(0,fMainFrame1332,504,102,kSunkenFrame);
	fRootEmbeddedCanvasCurve->SetName("fRootEmbeddedCanvasCurve");
	wfRootEmbeddedCanvasCurve = fRootEmbeddedCanvasCurve->GetCanvasWindowId();
	c135 = new TCanvas("c135", 10, 10, wfRootEmbeddedCanvasCurve);
	fRootEmbeddedCanvasCurve->AdoptCanvas(c135);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasCurve, new TGLayoutHints(kLHintsLeft | kLHintsTop
																		   | kLHintsExpandX | kLHintsExpandY,
																		   2,2,2,2));
	fRootEmbeddedCanvasCurve->MoveResize(170,500,800,200);

	// [Entry of matrix to be recorded]
	TGGC *uGC;
	TGFont *ufont;
	ufont = gClient->GetFont("-*-helvetica-medium-r-*-*-12-*-*-*-*-*-iso8859-1");

	// Save the coincident spectrum
	// set the name of the spectrum
	fTextEntryCoincName = new TGTextEntry(fMainFrame1332, "Matrix", -1); 
	fTextEntryCoincName->SetMaxLength(4096);
	fTextEntryCoincName->SetAlignment(kTextLeft);
	fTextEntryCoincName->SetText("h1Coinc_g");
	fMainFrame1332->AddFrame(fTextEntryCoincName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryCoincName->MoveResize(8, 500, 155, 27); 
	// set the name of the root file
	fTextEntryCoincRootName = new TGTextEntry(fMainFrame1332, "Matrix", -1); 
	fTextEntryCoincRootName->SetMaxLength(4096);
	fTextEntryCoincRootName->SetAlignment(kTextLeft);
	fTextEntryCoincRootName->SetText("Coincidence_N.root");
	fMainFrame1332->AddFrame(fTextEntryCoincRootName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryCoincRootName->MoveResize(8, 530, 155, 27); 
	// [Save] coincidence spectrum
	fTextButtonSaveCoinc = new TGTextButton(fMainFrame1332,"Save Coinc.",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonSaveCoinc->SetTextJustify(36);
	fTextButtonSaveCoinc->SetMargins(0,0,0,0);
	fTextButtonSaveCoinc->SetWrapLength(-1);
	fTextButtonSaveCoinc->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonSaveCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonSaveCoinc->MoveResize(8,560,155,27);
	fTextButtonSaveCoinc->Connect("Clicked()", "MyMainFrame", this, "DoSaveCoinc()"); 
	// // [Save] scaled efficiency curve
	// fTextButtonSaveCurve = new TGTextButton(fMainFrame1332,"Save Eff. Curve",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	// fTextButtonSaveCurve->SetTextJustify(36);
	// fTextButtonSaveCurve->SetMargins(0,0,0,0);
	// fTextButtonSaveCurve->SetWrapLength(-1);
	// fTextButtonSaveCurve->Resize(88,27);
	// fMainFrame1332->AddFrame(fTextButtonSaveCurve, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	// fTextButtonSaveCurve->MoveResize(8,590,155,27);
	// fTextButtonSaveCurve->Connect("Clicked()", "MyMainFrame", this, "DoSaveCurve()"); 

	
	// // [Record] coincidence spectrum
	// fTextButtonRecord = new TGTextButton(fMainFrame1332,"Record",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	// fTextButtonRecord->SetTextJustify(36);
	// fTextButtonRecord->SetMargins(0,0,0,0);
	// fTextButtonRecord->SetWrapLength(-1);
	// fTextButtonRecord->Resize(88,27);
	// fMainFrame1332->AddFrame(fTextButtonRecord, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	// fTextButtonRecord->MoveResize(8,530,70,27);
	// fTextButtonRecord->Connect("Clicked()", "MyMainFrame", this, "DoRecord()");

	// // [Input] fill into the coincidence matrix
	// // for recording
	// fTextButtonInput = new TGTextButton(fMainFrame1332,"In.",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	// fTextButtonInput->SetTextJustify(36);
	// fTextButtonInput->SetMargins(0,0,0,0);
	// fTextButtonInput->SetWrapLength(-1);
	// fTextButtonInput->Resize(88,27);
	// fMainFrame1332->AddFrame(fTextButtonInput, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	// fTextButtonInput->MoveResize(8,580,70,27); 
	// fTextButtonInput->MoveResize(950,260,30,27); 
	// fTextButtonInput->Connect("Clicked()", "MyMainFrame", this, "DoInput()"); 
	
	// [Exit] 
	fTextButtonExit = new TGTextButton(fMainFrame1332,"Exit", "gApplication->Terminate(0)"); 
	fTextButtonExit->SetTextJustify(36);
	fTextButtonExit->SetMargins(0,0,0,0);
	fTextButtonExit->SetWrapLength(-1);
	fTextButtonExit->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonExit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonExit->MoveResize(8,670,155,27);
	
	fMainFrame1332->AddFrame(fLabelSigma, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));

	fMainFrame2741->AddFrame(fMainFrame1332, new TGLayoutHints(kLHintsExpandX | kLHintsExpandY));
	fMainFrame1332->MoveResize(0,0,1000, 800); 

	fMainFrame2741->SetMWMHints(kMWMDecorAll,
								kMWMFuncAll,
								kMWMInputModeless);
	fMainFrame2741->MapSubwindows();

	fMainFrame2741->Resize(fMainFrame2741->GetDefaultSize());
	fMainFrame2741->MapWindow();
	fMainFrame2741->Resize(1000, 750);
}

	


void GamGam2(const char* fName) {
	gErrorIgnoreLevel = kWarning; 
	gStyle->SetOptStat(0000);
	
	TFile *inroot = new TFile(fName, "READ");
	inroot->ls();

	new MyMainFrame(inroot);	
}  
