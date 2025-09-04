// Mainframe macro generated from application: /home/yongchi/ROOT/root-build/bin/root.exe
// By ROOT version 6.14/06 on 2020-05-03 14:03:40

// Author: Yongchi Xiao
// Created: 05/2020

// Updated with ROOT 6.20

#ifndef ROOT_TGDockableFrame
#include "TGDockableFrame.h"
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
#ifndef ROOT_TGColorSelect
#include "TGColorSelect.h"
#endif
#ifndef ROOT_TGButton
#include "TGButton.h"
#endif
#ifndef ROOT_TRootContextMenu
#include "TRootContextMenu.h"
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

#include "Riostream.h"

class MyMainFrame {
private:
	RQ_OBJECT("MyMainFrame");
	TGMainFrame *fMainFrame1201;
	TRootEmbeddedCanvas *fRootEmbeddedCanvas1;
	Int_t wfRootEmbeddedCanvas1;
	TCanvas *c124;
	TRootEmbeddedCanvas *fRootEmbeddedCanvas2;
	Int_t wfRootEmbeddedCanvas2;
	TCanvas *c125;
	TGComboBox *fComboBoxLoad;
	TGNumberEntry *fNumberEntryRebin;
	TGLabel *fLabelRebin;
	TGComboBox *fComboBoxLoad2;
	TGComboBox *fComboBoxLoad3;
	TGTextButton *fTextButtonExit;
	TGTextButton *fTextButtonFit;
	TGTextButton *fTextButtonResetZoomer;
	TGStatusBar *fStatusBarFit; 
	
	// sliders
	TGDoubleHSlider *sliderZoom;
	TGDoubleHSlider *sliderFitRange;
	TGHSlider *sliderCent;

	// checkbox
	TGCheckButton *fTextButtonCheckbox;

	// graphics
	TLine *fitLow;
	TLine *fitHigh;
	TPolyMarker *peakMarker;
	TF1 *fPeak; 
	
private:
	TFile *myroot;
	TH1D *h1;
	TH1D *h2;
	TH1D *h3;
	bool isLinked; 
	
public:
	MyMainFrame(TFile *);
	~MyMainFrame();

public:
	TH1D* CiteHistogram(TH1D *); 
	
public:
	// slot functions
	void DoLoad(Int_t);
	void DoLoad2(Int_t);
	void DoLoad3(Int_t);
	void DoRebin(Long_t);
	void DoZoom();
	void DoResetZoom(); 
	void DoLinkZoom(Bool_t); 
	void DoZoomFitRange();
	void DoSelectPeak(Int_t);
	void DoFit();
};

MyMainFrame::~MyMainFrame() {
	fMainFrame1201->Cleanup();
	delete fMainFrame1201; 
}

TH1D* MyMainFrame::CiteHistogram(TH1D *h1) {
	TH1D *h1_ = new TH1D();
	h1_->Add(h1);
    h1_->GetXaxis()->SetNdivisions(108);
    h1_->GetXaxis()->SetLabelSize(0.065);
    h1_->GetYaxis()->SetNdivisions(108);
    h1_->GetYaxis()->SetLabelSize(0.065);
	h1_->SetLineColor(h1->GetLineColor()); 
	
	return h1_; 
}

void MyMainFrame::DoLoad(Int_t t) {
	TH1D *h_ = new TH1D();
	myroot->GetObject(myroot->GetListOfKeys()->At(t)->GetName(), h_);
	h1 = new TH1D();
	h1->Add(h_);
	h1->GetXaxis()->SetRangeUser(10, 3600);

	// plot
	fRootEmbeddedCanvas1->GetCanvas()->cd();
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1); 
	h1_->Draw("hist"); 
	fRootEmbeddedCanvas1->GetCanvas()->Update();
	// 
	fRootEmbeddedCanvas2->GetCanvas()->cd();
	h1_->Draw("hist"); 
	fRootEmbeddedCanvas2->GetCanvas()->Update();
}

void MyMainFrame::DoLoad2(Int_t t) {
	TH1D *h_ = new TH1D();
	myroot->GetObject(myroot->GetListOfKeys()->At(t)->GetName(), h_);
	h2 = new TH1D();
	h2->Add(h_);
	h2->GetXaxis()->SetRangeUser(10, 3600);
	h2->SetLineColor(kRed); 

	// plot
	fRootEmbeddedCanvas2->GetCanvas()->cd();
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1); 
	TH1D *h2_ = new TH1D();
	h2_ = CiteHistogram(h2); 
	TH1D *h3_ = new TH1D();
	h3_ = CiteHistogram(h1);
	h1_->Draw("hist");
	h2_->Draw("samehist");
	if(h3_->Integral() > 1) h3_->Draw("samehist");
	fRootEmbeddedCanvas2->GetCanvas()->Update(); 
}

void MyMainFrame::DoLoad3(Int_t t) {
	TH1D *h_ = new TH1D();
	myroot->GetObject(myroot->GetListOfKeys()->At(t)->GetName(), h_);
	h3 = new TH1D();
	h3->Add(h_);
	h3->GetXaxis()->SetRangeUser(10, 3600);
	h3->SetLineColor(kBlack); 

	// plot
	fRootEmbeddedCanvas2->GetCanvas()->cd();
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1); 
	TH1D *h2_ = new TH1D();
	h2_ = CiteHistogram(h2); 
	TH1D *h3_ = new TH1D();
	h3_ = CiteHistogram(h1);
	h1_->Draw("hist");
	h2_->Draw("samehist");
	h3_->Draw("samehist");
	fRootEmbeddedCanvas2->GetCanvas()->Update(); 
}

void MyMainFrame::DoRebin(Long_t t) {
	if((bool)h1) {
		TH1D *h1_ = new TH1D();
		h1_ = CiteHistogram(h1);
		h1_->Rebin((int)fNumberEntryRebin->GetNumber());
		h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
                                      sliderZoom->GetMaxPosition()); // zoom
		// replot
		// canvas 1
		fRootEmbeddedCanvas1->GetCanvas()->cd();
		h1_->Draw("hist"); 
		fRootEmbeddedCanvas1->GetCanvas()->Update();
		// canvas 2
		fRootEmbeddedCanvas2->GetCanvas()->cd();
		if(isLinked) h1_->Draw("hist"); 
		fRootEmbeddedCanvas2->GetCanvas()->Update();		
	}

	if(h2->Integral() > 1) {
		TH1D *h2_ = new TH1D();
		h2_ = CiteHistogram(h2);
		h2_->Rebin((int)fNumberEntryRebin->GetNumber());
		h2_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition()); // zoom
		
		// replot
		fRootEmbeddedCanvas2->GetCanvas()->cd();
		if(isLinked) h2_->Draw("samehist"); 
		fRootEmbeddedCanvas2->GetCanvas()->Update();				
	}

	if(h3->Integral() > 1) {
		TH1D *h3_ = new TH1D();
		h3_ = CiteHistogram(h3);
		h3_->Rebin((int)fNumberEntryRebin->GetNumber());
		h3_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
										  sliderZoom->GetMaxPosition()); // zoom
		
		// replot
		fRootEmbeddedCanvas2->GetCanvas()->cd();
		if(isLinked) h3_->Draw("samehist"); 
		fRootEmbeddedCanvas2->GetCanvas()->Update();				
	}
}

void MyMainFrame::DoZoom() {
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1);
	h1_->Rebin((int)fNumberEntryRebin->GetNumber());
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom
	// replot
	// canvas 1
	fRootEmbeddedCanvas1->GetCanvas()->cd();
	h1_->Draw("hist"); 
	fRootEmbeddedCanvas1->GetCanvas()->Update();
	// canvas 2
	fRootEmbeddedCanvas2->GetCanvas()->cd();
	if(isLinked) h1_->Draw("hist"); 
	fRootEmbeddedCanvas2->GetCanvas()->Update();		

	if(h2->Integral() > 1) {
		TH1D *h2_ = new TH1D();
		h2_ = CiteHistogram(h2);
		h2_->Rebin((int)fNumberEntryRebin->GetNumber());
		h2_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition()); // zoom
		// replot
		fRootEmbeddedCanvas2->GetCanvas()->cd();
		if(isLinked) h2_->Draw("samehist"); 
		fRootEmbeddedCanvas2->GetCanvas()->Update();				
	}

	if(h3->Integral() > 1) {
		TH1D *h3_ = new TH1D();
		h3_ = CiteHistogram(h3);
		h3_->Rebin((int)fNumberEntryRebin->GetNumber());
		h3_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition()); // zoom
		// replot
		fRootEmbeddedCanvas2->GetCanvas()->cd();
		if(isLinked) h3_->Draw("samehist"); 
		fRootEmbeddedCanvas2->GetCanvas()->Update();				
	}

	// adjust the other double slider for fit range
	sliderFitRange->SetRange(sliderZoom->GetMinPosition(), sliderZoom->GetMaxPosition());
	// sliderFitRange->SetPosition((sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0+100,
	// 							(sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0-100);
	sliderFitRange->SetPosition(sliderZoom->GetMinPosition()+50,
								sliderZoom->GetMaxPosition()-50); 

	// adjust the slider to pick the centroid
    sliderCent->SetRange(sliderZoom->GetMinPosition(),
                         sliderZoom->GetMaxPosition());

}

void MyMainFrame::DoResetZoom() {
	double mid = (sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0; 
    sliderZoom->SetPosition(mid-150, mid+150); 

}

void MyMainFrame::DoLinkZoom(Bool_t isLinked_) {
	isLinked = isLinked_;
	// cout << "Now setting link zoom option to "
	// 	 << isLinked << endl;
}

void MyMainFrame::DoZoomFitRange() {	
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1);
	// rebin and zoom
	h1_->Rebin((int)fNumberEntryRebin->GetNumber());
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom

	fitLow = new TLine(sliderFitRange->GetMinPosition(), h1_->GetMinimum(),
                       sliderFitRange->GetMinPosition(), h1_->GetMaximum());
    fitHigh = new TLine(sliderFitRange->GetMaxPosition(), h1_->GetMinimum(),
                        sliderFitRange->GetMaxPosition(), h1_->GetMaximum());
    fitLow->SetLineColor(kBlack);
    fitHigh->SetLineColor(kBlack);

	// replot
	fRootEmbeddedCanvas1->GetCanvas()->cd();
	h1_->Draw("hist");
	fitLow->Draw("same");
	fitHigh->Draw("same");
	fRootEmbeddedCanvas1->GetCanvas()->Update();

}

void MyMainFrame::DoSelectPeak(Int_t t) {
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1);
	// rebin and zoom
	h1_->Rebin((int)fNumberEntryRebin->GetNumber());
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom

	double px = sliderCent->GetPosition();
    double py = h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition()));
    py *= 1.02;

    peakMarker = new TPolyMarker(1, &px, &py);
    peakMarker->SetMarkerStyle(20);
    peakMarker->SetMarkerColor(2);

	// replot
	fRootEmbeddedCanvas1->GetCanvas()->cd();
	h1_->Draw("hist");
	peakMarker->Draw("same");
	fRootEmbeddedCanvas1->GetCanvas()->Update();
}

void MyMainFrame::DoFit() {
	TH1D *h1_ = new TH1D();
	h1_ = CiteHistogram(h1);
	// rebin and zoom
	h1_->Rebin((int)fNumberEntryRebin->GetNumber());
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
    fPeak->SetParLimits(2, 1.0, sliderCent->GetPosition()*0.5/100/2.35*2);
    // fit and plot
    h1_->Fit("fPeak", "RB0QL");
	// replot
	fRootEmbeddedCanvas1->GetCanvas()->cd();
	h1_->Draw("hist");
	fPeak->Draw("same");
	fRootEmbeddedCanvas1->GetCanvas()->Update();

	// update status bar
	fStatusBarFit->AddText(Form("%.1lf (%.1lf)",
                                fPeak->GetParameter(1),
                                fPeak->GetParameter(2))); 
	
}


MyMainFrame::MyMainFrame(TFile *inroot) {
	myroot = inroot; 
	isLinked = false; 

	h1 = new TH1D("", "", 3600, 0, 3600); 
	h2 = new TH1D("", "", 3600, 0, 3600); 
	h3 = new TH1D("", "", 3600, 0, 3600); 
	
	// main frame
	fMainFrame1201 = new TGMainFrame(gClient->GetRoot(),10,10,kMainFrame | kVerticalFrame);
	fMainFrame1201->SetName("fMainFrame1201");
	fMainFrame1201->SetLayoutBroken(kTRUE);

	// embedded canvas
	fRootEmbeddedCanvas1 = new TRootEmbeddedCanvas(0,fMainFrame1201,720,205,kSunkenFrame);
	fRootEmbeddedCanvas1->SetName("fRootEmbeddedCanvas1");
	wfRootEmbeddedCanvas1 = fRootEmbeddedCanvas1->GetCanvasWindowId();
	c124 = new TCanvas("c124", 10, 10, wfRootEmbeddedCanvas1);
	fRootEmbeddedCanvas1->AdoptCanvas(c124);
	fMainFrame1201->AddFrame(fRootEmbeddedCanvas1, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fRootEmbeddedCanvas1->MoveResize(175,8,720,205);

	// embedded canvas
	fRootEmbeddedCanvas2 = new TRootEmbeddedCanvas(0,fMainFrame1201,750,205,kSunkenFrame);
	fRootEmbeddedCanvas2->SetName("fRootEmbeddedCanvas2");
	wfRootEmbeddedCanvas2 = fRootEmbeddedCanvas2->GetCanvasWindowId();
	c125 = new TCanvas("c125", 10, 10, wfRootEmbeddedCanvas2);
	fRootEmbeddedCanvas2->AdoptCanvas(c125);
	fMainFrame1201->AddFrame(fRootEmbeddedCanvas2, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fRootEmbeddedCanvas2->MoveResize(175,290,720,205);

	ULong_t ucolor;        // will reflect user color changes
	gClient->GetColorByName("#ffffff",ucolor);

	// combo box
	// load the main gamma spectrum
	fComboBoxLoad = new TGComboBox(fMainFrame1201,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxLoad->SetName("fComboBoxLoad");
	fComboBoxLoad2 = new TGComboBox(fMainFrame1201,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxLoad2->SetName("fComboBoxLoad2");
	fComboBoxLoad3 = new TGComboBox(fMainFrame1201,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxLoad3->SetName("fComboBoxLoad3");
	int total = 0;
    TKey *key;
    TIter next((TList *)inroot->GetListOfKeys());
    while ((bool)(key = (TKey *)next())) {
        TClass *cl = gROOT->GetClass(key->GetClassName());
        if(cl->InheritsFrom("TH1D")) {
            TH1D *h = (TH1D*)key->ReadObj();
            printf("TH1D obj. found: %s \n", h->GetName());
            fComboBoxLoad->AddEntry(h->GetName(), total);
            fComboBoxLoad2->AddEntry(h->GetName(), total);
            fComboBoxLoad3->AddEntry(h->GetName(), total++);
        }
    }
	fComboBoxLoad->Resize(170,25);
	fComboBoxLoad->Select(-1);
	fMainFrame1201->AddFrame(fComboBoxLoad, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxLoad->MoveResize(2,8,170,25);
	fComboBoxLoad->Connect("Selected(Int_t)", "MyMainFrame", this, "DoLoad(Int_t)"); 

	gClient->GetColorByName("#ffffff",ucolor);

	// combo box
	// load - 2
	fComboBoxLoad2->Resize(170,25);
	fComboBoxLoad2->Select(-1);
	fMainFrame1201->AddFrame(fComboBoxLoad2, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxLoad2->MoveResize(2,290,170,25);
	fComboBoxLoad2->Connect("Selected(Int_t)", "MyMainFrame", this, "DoLoad2(Int_t)"); 
	// load - 3
	fComboBoxLoad3->Resize(170,25);
	fComboBoxLoad3->Select(-1);
	fMainFrame1201->AddFrame(fComboBoxLoad3, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxLoad3->MoveResize(2,320,170,25);
	fComboBoxLoad3->Connect("Selected(Int_t)", "MyMainFrame", this, "DoLoad3(Int_t)"); 

	// [Rebin]
	fNumberEntryRebin = new TGNumberEntry(fMainFrame1201, 0, 4, 990,
										  TGNumberFormat::kNESInteger,
										  TGNumberFormat::kNEANonNegative,
										  TGNumberFormat::kNELLimitMinMax,
										  1, 6); 
										  
	fNumberEntryRebin->SetName("fNumberEntryRebin");
	fNumberEntryRebin->SetIntNumber(1); 
	fMainFrame1201->AddFrame(fNumberEntryRebin, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fNumberEntryRebin->MoveResize(2,38,80,25);
	fNumberEntryRebin->Connect("ValueSet(Long_t)", "MyMainFrame", this, "DoRebin(Long_t)"); 
	// associated label
	fLabelRebin = new TGLabel(fMainFrame1201,"Rebin");
	fLabelRebin->SetTextJustify(36);
	fLabelRebin->SetMargins(0,0,0,0);
	fLabelRebin->SetWrapLength(-1);
	fMainFrame1201->AddFrame(fLabelRebin, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelRebin->MoveResize(88,38,72,24);

	gClient->GetColorByName("#ffffff",ucolor);


	// checkbox
	fTextButtonCheckbox = new TGCheckButton(fMainFrame1201,"Sync");
	fTextButtonCheckbox->SetTextJustify(36);
	fTextButtonCheckbox->SetMargins(0,0,0,0);
	fTextButtonCheckbox->SetWrapLength(-1);
	//	fTextButtonCheckbox->
	fMainFrame1201->AddFrame(fTextButtonCheckbox, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonCheckbox->MoveResize(2, 220, 70, 25);  
	fTextButtonCheckbox->Connect("Toggled(Bool_t)", "MyMainFrame", this, "DoLinkZoom(Bool_t)"); 
	
	gClient->GetColorByName("#e8e8e8",ucolor);
	
	// sliders
	// zoom
    sliderZoom = new TGDoubleHSlider(fMainFrame1201,504,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
    sliderZoom->SetName("sliderZoom");
    sliderZoom->SetRange(10, 3600);
    sliderZoom->SetPosition(10, 210);
    fMainFrame1201->AddFrame(sliderZoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
    sliderZoom->MoveResize(175,220,720,20);
    sliderZoom->Connect("PositionChanged()", "MyMainFrame", this, "DoZoom()");

	// [Reset]
	fTextButtonResetZoomer = new TGTextButton(fMainFrame1201,"Reset",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonResetZoomer->SetTextJustify(36);
	fTextButtonResetZoomer->SetMargins(0,0,0,0);
	fTextButtonResetZoomer->SetWrapLength(-1);
	fMainFrame1201->AddFrame(fTextButtonResetZoomer, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonResetZoomer->MoveResize(80, 220, 70, 25);
	fTextButtonResetZoomer->Connect("Clicked()", "MyMainFrame", this, "DoResetZoom()");
	
	// select fit range
	sliderFitRange = new TGDoubleHSlider(fMainFrame1201,600,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
    sliderFitRange->SetName("sliderFitRange");
    sliderFitRange->SetRange(0, 3600); // +/- 50 keV around the expected centroid            
    sliderFitRange->SetPosition(0, 500);
    fMainFrame1201->AddFrame(sliderFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
    sliderFitRange->MoveResize(175,240,720,20);
    sliderFitRange->Connect("PositionChanged()", "MyMainFrame", this, "DoZoomFitRange()");
	// select expected centroid
	sliderCent = new TGHSlider(fMainFrame1201,504,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
    sliderCent->SetName("sliderCent");
    sliderCent->SetRange(0, 3600);
    sliderCent->SetPosition(10);
    fMainFrame1201->AddFrame(sliderCent, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
    sliderCent->MoveResize(175,260,720,25);
    sliderCent->Connect("PositionChanged(Int_t)", "MyMainFrame", this, "DoSelectPeak(Int_t)");

	
	// [Exit]
	fTextButtonExit = new TGTextButton(fMainFrame1201,"Exit",
									   "gApplication->Terminate(0)"); 
	fTextButtonExit->SetTextJustify(36);
	fTextButtonExit->SetMargins(0,0,0,0);
	fTextButtonExit->SetWrapLength(-1);
	fTextButtonExit->Resize(170,25);
	// fTextButtonExit->SetState(kButtonDown);
	fMainFrame1201->AddFrame(fTextButtonExit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonExit->MoveResize(2,471,170,25);

	// [Fit]
	fTextButtonFit = new TGTextButton(fMainFrame1201,"Fit",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonFit->SetTextJustify(36);
	fTextButtonFit->SetMargins(0,0,0,0);
	fTextButtonFit->SetWrapLength(-1);
	fTextButtonFit->Resize(168,25);
	fMainFrame1201->AddFrame(fTextButtonFit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonFit->MoveResize(2,262,70,25);
	fTextButtonFit->Connect("Clicked()", "MyMainFrame", this, "DoFit()"); 
    // Status bar
    fStatusBarFit = new TGStatusBar(fMainFrame1201,120,32);
    fStatusBarFit->SetName("Fit Centroid");
    fStatusBarFit->DrawBorder();
    fMainFrame1201->AddFrame(fStatusBarFit,
                             new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
    fStatusBarFit->MoveResize(80, 262, 70, 25); 



	
	fMainFrame1201->SetMWMHints(kMWMDecorAll,
								kMWMFuncAll,
								kMWMInputModeless);
	fMainFrame1201->MapSubwindows();

	fMainFrame1201->Resize(fMainFrame1201->GetDefaultSize());
	fMainFrame1201->MapWindow();
	fMainFrame1201->Resize(898,510);
}  

void GammaViewer(const char* fName) {
	gErrorIgnoreLevel = kWarning;
    gStyle->SetOptStat(0000);

    TFile *inroot = new TFile(fName, "READ");
    inroot->ls();

    new MyMainFrame(inroot);
}
