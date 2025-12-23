void RatioMethod()
{
    
    gROOT->Reset();
    gROOT->Clear();
    //    gROOT->SetStyle("Plain");
    //    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(0);
    TStyle *MyStyle = new TStyle("MyStyle","My Style");
    MyStyle->SetPadBorderMode(0);
    MyStyle->SetPadLeftMargin(0.15);
    MyStyle->SetPadRightMargin(0.15);
    MyStyle->SetPadTopMargin(0.15);
    MyStyle->SetPadBottomMargin(0.15);
    MyStyle->SetTitleOffset(1.15,"X");
    MyStyle->SetTitleOffset(1.8,"Y");
    //    MyStyle->SetLabelFont(62,"XY");
    //    MyStyle->SetLabelSize(0.15,"XY");
    //    MyStyle->SetTitleFont(62,"XY");
    //    MyStyle->SetTitleSize(0.15,"XY");
        MyStyle->SetOptTitle(0);
        MyStyle->SetOptStat(0);
    gROOT->SetStyle("MyStyle");
    
    char root_file[10000], new_root_file[512];
    Double_t Xmean_Si[4] = {11.08,13.62,0.,0.};
    Double_t Ymean_Si[4] = {-8.,-5.18,0.,0.};

    TFile* file_rm = new TFile("g4_st.root");
    TTree* tree_rm  = (TTree*) file_rm ->Get("101");
    tree_rm ->SetAlias("s0_x" ,"cal::sweeper.segtargadc.x[0]");
    tree_rm ->SetAlias("s1_x" ,"cal::sweeper.segtargadc.x[1]");
    tree_rm ->SetAlias("s2_x" ,"cal::sweeper.segtargadc.x[2]");
    tree_rm ->SetAlias("s3_x" ,"cal::sweeper.segtargadc.x[3]");
    tree_rm ->SetAlias("s0_y" ,"cal::sweeper.segtargadc.y[0]");
    tree_rm ->SetAlias("s1_y" ,"cal::sweeper.segtargadc.y[1]");
    tree_rm ->SetAlias("s2_y" ,"cal::sweeper.segtargadc.y[2]");
    tree_rm ->SetAlias("s3_y" ,"cal::sweeper.segtargadc.y[3]");
    tree_rm ->SetAlias("s0_de","cal::sweeper.segtargadc.anode[0]");
    tree_rm ->SetAlias("s1_de","cal::sweeper.segtargadc.anode[1]");
    tree_rm ->SetAlias("s2_de","cal::sweeper.segtargadc.anode[2]");
    tree_rm ->SetAlias("s3_de","cal::sweeper.segtargadc.anode[3]");
    tree_rm ->SetAlias("tof_a1900_pot","cal::sweeper.tof.a1900_pot");
    
    tree_rm->SetAlias("d_Si0_Si1","1.667*10."); // 1.6764 cm
    tree_rm->SetAlias("d_Si1_Si2","1.667*10."); // 1.6764 cm
    tree_rm->SetAlias("d_Si2_Si3","1.667*10."); // 1.6764 cm

    tree_rm ->SetAlias("theta_x_s0s1" ,"atan((s1_x-s0_x)/d_Si0_Si1)");
    tree_rm ->SetAlias("theta_y_s0s1" ,"atan((s1_y-s0_y)/d_Si0_Si1)");
    tree_rm ->SetAlias("theta_x_s2s3" ,"atan((s3_x-s2_x)/d_Si2_Si3)");
    tree_rm ->SetAlias("theta_y_s2s3" ,"atan((s3_y-s2_y)/d_Si2_Si3)");

//    tree_rm ->SetAlias("s2_x_proj" ,"s0_x + (d_Si0_Si1+d_Si1_Si2/2)*tan(theta_x_s0s1)"); // middle of Be2
    tree_rm ->SetAlias("s2_x_proj" ,"s0_x + (d_Si0_Si1+d_Si1_Si2)*tan(theta_x_s0s1)"); // middle of Si3
    tree_rm ->SetAlias("theta_x_s0s1s2" ,"atan((s2_x-s2_x_proj)/(d_Si2_Si3/2))");
    tree_rm ->SetAlias("s2_y_proj" ,"s0_y + (d_Si0_Si1+d_Si1_Si2/2)*tan(theta_y_s0s1)");
    tree_rm ->SetAlias("theta_y_s0s1s2" ,"atan((s2_y-s2_y_proj)/(d_Si2_Si3/2))");

    tree_rm ->SetAlias("A_beam","33.0053*1.");//33Mg
//    tree_rm ->SetAlias("A_beam","33.9968*1.");//34Al
//    tree_rm ->SetAlias("A_beam","35.9866*1.");//36Si
//    tree_rm ->SetAlias("A_beam","11.*1.");//unknown

    tree_rm ->SetAlias("m_beam","A_beam*931.");
    tree_rm ->SetAlias("m_target","9.0122*931.");
    tree_rm ->SetAlias("m_ratio","m_beam/m_target");
    tree_rm ->SetAlias("A_coef","(1/m_ratio)*(1/m_ratio)*1/(tan(theta_x_s0s1s2)*tan(theta_x_s0s1s2))");
    tree_rm ->SetAlias("B_coef","(1/m_ratio)*(1/m_ratio)*2/tan(theta_x_s0s1s2)");
    tree_rm ->SetAlias("C_coef","(1/m_ratio)*(1/m_ratio)-1");
    tree_rm ->SetAlias("Delta","B_coef*B_coef - 4*A_coef*C_coef");
    tree_rm ->SetAlias("theta_cm","(-B_coef + sqrt(Delta))/(2*A_coef)");
    
    tree_rm->SetAlias("c_light","29.9792458*1."); // cm/ns
    tree_rm->SetAlias("d_1900_pot","10.44*1.e2");   // 10.44 m
    tree_rm->SetAlias("beta_1900_pot","d_1900_pot/(c_light*tof_a1900_pot)");
    tree_rm->SetAlias("gamma_1900_pot","1./sqrt(1. - beta_1900_pot*beta_1900_pot)");
//    tree_rm ->SetAlias("EK_inc","A_beam*(gamma_1900_pot - 1.)");
//    tree_rm ->SetAlias("P_inc","sqrt(EK_inc*(EK_inc + 2.*m_beam))");
//    tree_rm ->SetAlias("E_inc","EK_inc + m_beam");
//    tree_rm ->SetAlias("beta","P_inc/E_inc");
//    tree_rm ->SetAlias("gamma","1./sqrt(1 - beta*beta)");
//    tree_rm ->SetAlias("theta_cm","acos( ( 1 - gamma_1900_pot*gamma_1900_pot*tan(theta_x_s0s1s2) )/( 1 + gamma_1900_pot*gamma_1900_pot*tan(theta_x_s0s1s2) ) )");
    
//    tree_rm ->SetAlias("theta_cm","atan(sin(theta_x_s2s3-theta_x_s0s1)/cos(theta_x_s2s3-theta_x_s0s1) + m_beam/m_target)");
    tree_rm ->SetAlias("theta_cm","acos( (cos(theta_x_s2s3)+beta_1900_pot)/(1 + beta_1900_pot*cos(theta_x_s2s3)) )");

//    tree_rm->Draw("s3_de:tof_a1900_pot>>hdes0(100,73,77,100,0,1000)","","col");
//    tree_rm ->Draw("s0_de:tof_a1900_pot>>hdes0(100,65,85,100,0,7000)","","col");
//    tree_rm->Draw("s0_de:s1_de","","col");//:tof_a1900_pot>>hdes0(100,73,77,100,0,1000)","","col");
//    gPad->SetLogz();
//    return;
    //    TEllipse* si_el;
    //
    //    auto desi_c = new TCanvas("desi_c","desi_c",600,600);
    //    desi_c->Divide(2,2);
    //
    //    c_id++; desi_c->cd(c_id);
    //    tree_rm ->Draw("s0_de:tof_a1900_pot>>hdes0(100,65,85,100,0,7000)","","col");
    //    auto hdes0 = (TH1F*)gDirectory->Get("hdes0");
    //    hdes0->GetXaxis()->CenterTitle(); hdes0->GetXaxis()->SetTitle("Si[0] - ToF 1900-Pot");
    //    gPad->SetLogz();
    //    TEllipse* si_el;
    //
    //    auto desi_c = new TCanvas("desi_c","desi_c",600,600);
    //    desi_c->Divide(2,2);
    //
    //    c_id++; desi_c->cd(c_id);
    //    tree_rm ->Draw("s0_de:tof_a1900_pot>>hdes0(100,65,85,100,0,7000)","","col");
    //    auto hdes0 = (TH1F*)gDirectory->Get("hdes0");
    //    hdes0->GetXaxis()->CenterTitle(); hdes0->GetXaxis()->SetTitle("Si[0] - ToF 1900-Pot");
    //    gPad->SetLogz();
    
    // Cuts
    // ---> Unknown
//    tree_rm ->SetAlias("A1_s0","tof_a1900_pot>73.5 && tof_a1900_pot<76.5 && s0_de>200 && s0_de<500");
//    tree_rm ->SetAlias("A1_s1","tof_a1900_pot>73.5 && tof_a1900_pot<76.5 && s1_de>400 && s1_de<650");
//    tree_rm ->SetAlias("A1_s2","tof_a1900_pot>73.5 && tof_a1900_pot<76.5 && s2_de>450 && s2_de<700");
//    tree_rm ->SetAlias("A1_s3","tof_a1900_pot>73.5 && tof_a1900_pot<76.5 && s3_de>250 && s3_de<650");
//    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>81 && tof_a1900_pot<82.5 && s0_de>3000 && s0_de<4000 && s1_de>3600 && s1_de<4400 && s2_de>3500 && s2_de<6000");
//  tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>81 && tof_a1900_pot<82.5 && s0_de>3000 && s0_de<4000 && s1_de>3600 && s1_de<4400 && s2_de>3500 && s2_de<6000 && s3_de>4800 && s3_de<6000");

//    // ---> 33Mg
//    tree_rm ->SetAlias("A1_s0","tof_a1900_pot>81 && tof_a1900_pot<82.5 && s0_de>3000 && s0_de<4000");
//    tree_rm ->SetAlias("A1_s1","tof_a1900_pot>81 && tof_a1900_pot<82.5 && s1_de>3600 && s1_de<4400");
//    tree_rm ->SetAlias("A1_s2","tof_a1900_pot>81 && tof_a1900_pot<82.5 && s2_de>3500 && s2_de<6000");
//    tree_rm ->SetAlias("A1_s3","tof_a1900_pot>81 && tof_a1900_pot<82.5 && s3_de>4800 && s3_de<6000");
//    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>81 && tof_a1900_pot<82.5 && s0_de>3000 && s0_de<4000 && s1_de>3600 && s1_de<4400 && s2_de>3500 && s2_de<6000");
//    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>81 && tof_a1900_pot<82.5 && s0_de>3000 && s0_de<4000 && s1_de>3600 && s1_de<4400 && s2_de>3500 && s2_de<6000 && s3_de>4800 && s3_de<6000");

//    // ---> 34Al
    tree_rm ->SetAlias("A1_s0","tof_a1900_pot>77 && tof_a1900_pot<79 && s0_de>3200 && s0_de<3750");
    tree_rm ->SetAlias("A1_s1","tof_a1900_pot>77 && tof_a1900_pot<79 && s1_de>3900 && s1_de<4400");
    tree_rm ->SetAlias("A1_s2","tof_a1900_pot>77.5 && tof_a1900_pot<79 && s2_de>4500 && s2_de<5500");
    tree_rm ->SetAlias("A1_s3","tof_a1900_pot>77.5 && tof_a1900_pot<79 && s3_de>5200 && s3_de<6000");
    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>77 && tof_a1900_pot<79 && s0_de>3200 && s0_de<3750 && s1_de>3900 && s1_de<4400 && s2_de>4500 && s2_de<5500");
//    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>77 && tof_a1900_pot<79 && s0_de>3200 && s0_de<3750 && s1_de>3900 && s1_de<4400 && s2_de>4500 && s2_de<5500 && s3_de>5200 && s3_de<6000");

//    // ---> 36Si
//    tree_rm ->SetAlias("A1_s0","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s0_de>3700 && s0_de<4600");
//    tree_rm ->SetAlias("A1_s1","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s1_de>4500 && s1_de<5500");
//    tree_rm ->SetAlias("A1_s2","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s2_de>5000 && s2_de<6000");
//    tree_rm ->SetAlias("A1_s3","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s3_de>6000 && s3_de<7000");
//    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s0_de>3700 && s0_de<4600 && s1_de>4500 && s1_de<5500 && s2_de>5000 && s2_de<6000");
////    tree_rm ->SetAlias("A1"   ,"tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s0_de>3700 && s0_de<4600 && s1_de>4500 && s1_de<5500 && s2_de>5000 && s2_de<6000 && s3_de>6000 && s3_de<7000");

//    auto c1 = new TCanvas("c1","c1",600,600);
//    c1->Divide(3,1);
//    c1->cd(1); tree_rm ->Draw("beta_1900_pot","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s0_de>3700 && s0_de<4600");
//    c1->cd(2); tree_rm ->Draw("theta_x_s0s1s2*180/acos(-1)","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s0_de>3700 && s0_de<4600");
//    c1->cd(3); tree_rm ->Draw("theta_cm*180/acos(-1)","tof_a1900_pot>76.5 && tof_a1900_pot<77.5 && s0_de>3700 && s0_de<4600");
//    return;

//    tree_rm ->Draw("s0_de:tof_a1900_pot>>hdes0(100,65,85,100,0,7000)","A1_s0","col");
//    tree_rm ->Draw("s3_de:s2_de:s1_de","A1_s0","");//>>hde(100,3000,6000,100,3000,6000,100,3000,6000)
//    tree_rm ->Draw("s3_de:s0_de:tof_a1900_pot>>hdes0tof(100,0,7000,100,0,7000,100,0,7000,100,65,85)","","surf3");
//    gPad->SetLogz();
//    return;
    
    Int_t c_id = 0;
//    TLatex * si_la = new TLatex();
//    TEllipse* si_el;
//
//    auto desi_c = new TCanvas("desi_c","desi_c",600,600);
//    desi_c->Divide(2,2);
//
//    c_id++; desi_c->cd(c_id);
//    tree_rm ->Draw("s0_de:tof_a1900_pot>>hdes0(100,65,85,100,0,7000)","","col");
//    auto hdes0 = (TH1F*)gDirectory->Get("hdes0");
//    hdes0->GetXaxis()->CenterTitle(); hdes0->GetXaxis()->SetTitle("Si[0] - ToF 1900-Pot");
//    gPad->SetLogz();
//    si_la->SetTextColor(1);
//
//
//    si_la->DrawLatex(80,2500,"^{33}Mg")    ; si_la->Draw();
//    si_el = new TEllipse(81.5,3300,1.,400.); si_el->SetFillColor(-1); si_el->SetLineWidth(4); si_el->Draw();
//
//    si_la->DrawLatex(77,2700,"^{34}Al")  ; si_la->Draw();
//    si_el = new TEllipse(78,3500,1.,300.); si_el->SetFillColor(-1); si_el->SetLineWidth(4); si_el->Draw();
//
//    si_la->DrawLatex(76,4500,"^{36}Si")  ; si_la->Draw();
//    si_el = new TEllipse(77,4100,1.,400.); si_el->SetFillColor(-1); si_el->SetLineWidth(4); si_el->Draw();
//
//    si_el = new TEllipse(75,300,1.,200.); si_el->SetFillColor(-1); si_el->SetLineWidth(4); si_el->Draw();
//
//    c_id++; desi_c->cd(c_id);
//    tree_rm ->Draw("s1_de:tof_a1900_pot>>hdes1(100,65,85,100,0,7000)","","col");
//    auto hdes1 = (TH1F*)gDirectory->Get("hdes1");
//    hdes1->GetXaxis()->CenterTitle(); hdes1->GetXaxis()->SetTitle("Si[1] - ToF 1900-Pot");
//    gPad->SetLogz();
//
//    c_id++; desi_c->cd(c_id);
//    tree_rm ->Draw("s2_de:tof_a1900_pot>>hdes2(100,65,85,100,0,7000)","","col");
//    auto hdes2 = (TH1F*)gDirectory->Get("hdes2");
//    hdes2->GetXaxis()->CenterTitle(); hdes2->GetXaxis()->SetTitle("Si[2] - ToF 1900-Pot");
//    gPad->SetLogz();
//
//    c_id++; desi_c->cd(c_id);
//    tree_rm ->Draw("s3_de:tof_a1900_pot>>hdes3(100,65,85,100,0,7000)","","col");
//    auto hdes3 = (TH1F*)gDirectory->Get("hdes3");
//    hdes3->GetXaxis()->CenterTitle(); hdes3->GetXaxis()->SetTitle("Si[3] - ToF 1900-Pot");
//    gPad->SetLogz();
//
////    desi_c  ->SaveAs("RatioMethod_ToF.png");
//
////    return;
///
//    new TCanvas();
//    tree_rm ->Draw("theta_x_s0s1s2:s0_x","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-11.08)<5 && abs(s1_x-13.62)<5 && abs(s0_y+8)<5 && abs(s1_y+5.18)<5","col");
//    gPad->SetLogz();
//    new TCanvas();
//    tree_rm ->Draw("theta_x_s0s1s2:s0_y","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-11.08)<5 && abs(s1_x-13.62)<5 && abs(s0_y+8)<5 && abs(s1_y+5.18)<5","col");
//    gPad->SetLogz();
//    return;

    
    TString Isotope[4] = {"Unknown","33Mg","34Al","36Si"};
    Int_t iso_id = 1;
    
//    tree_rm ->Draw("s0_y:s0_x>>hs0_x(100,-50,50,100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8","col");
//    tree_rm ->Draw("s1_y:s1_x>>hs0_x(100,-50,50,100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8","col");
//    tree_rm ->Draw("s2_y:s2_x>>hs0_x(100,-50,50,100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8","col");
//    gPad->SetLogz();
//    return;
    
    c_id = 0;
    auto c_ang = new TCanvas("c_ang","c_ang",800,400);
    c_ang->Divide(2,1);
//
//    // Incoming beam
//    c_id++; c_ang->cd(c_id);
//    gPad->SetLogy();
//    tree_rm ->Draw("s0_x>>hs0_x(100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5");
//    auto hs0_x = (TH1F*)gDirectory->Get("hs0_x");
//    hs0_x->SetLineColor(1); hs0_x->SetLineStyle(1);
//    hs0_x->GetXaxis()->CenterTitle(); hs0_x->GetXaxis()->SetTitle("Position-X (mm)");
//    hs0_x->GetYaxis()->CenterTitle(); hs0_x->GetYaxis()->SetTitle("Counts");
//    tree_rm ->Draw("s1_x>>hs1_x(100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","same");
//    auto hs1_x = (TH1F*)gDirectory->Get("hs1_x");
//    hs1_x->SetLineColor(1); hs1_x->SetLineStyle(2);
////    return;
//
//    auto *leg_s0s1_x = new TLegend(0.2,0.7,0.4,0.825);
//    leg_s0s1_x->SetHeader(Isotope[iso_id],"C");
//    leg_s0s1_x->AddEntry(hs0_x,"Si0_x","l");
//    leg_s0s1_x->AddEntry(hs1_x,"Si1_x","l");
//    leg_s0s1_x->SetTextSize(0.04);
//    leg_s0s1_x->SetFillColor(0);
//    leg_s0s1_x->Draw();
//
////    return;
//
//    c_id++; c_ang->cd(c_id);
//    gPad->SetLogy();
//    tree_rm ->Draw("s0_y>>hs0_y(100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5");
//    auto hs0_y = (TH1F*)gDirectory->Get("hs0_y");
//    hs0_y->SetLineColor(3); hs0_y->SetLineStyle(1);
//    hs0_y->GetXaxis()->CenterTitle(); hs0_y->GetXaxis()->SetTitle("Position-Y (mm)");
//    tree_rm ->Draw("s1_y>>hs1_y(100,-50,50)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","same");
//    auto hs1_y = (TH1F*)gDirectory->Get("hs1_y");
//    hs1_y->SetLineColor(3); hs1_y->SetLineStyle(2);
//
//    auto *leg_s0s1_y = new TLegend(0.2,0.7,0.4,0.825);
//    leg_s0s1_y->SetHeader(Isotope[iso_id],"C");
//    leg_s0s1_y->AddEntry(hs0_y,"Si0_y","l");
//    leg_s0s1_y->AddEntry(hs1_y,"Si1_y","l");
//    leg_s0s1_y->SetTextSize(0.04);
//    leg_s0s1_y->SetFillColor(0);
//    leg_s0s1_y->Draw();
//
////    return;
///
//    tree_rm ->Draw("(theta_y_s0s1s2*180/acos(-1)):(theta_x_s0s1s2*180/acos(-1))","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","col");
//    gPad->SetLogz();
//    return;
    
    c_id++; c_ang->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("(theta_x_s0s1s2*180/acos(-1))>>hbeam_theta_x(90,-90,90)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","EP");
    auto hbeam_theta_x = (TH1F*)gDirectory->Get("hbeam_theta_x");
    hbeam_theta_x->SetLineColor(4); hbeam_theta_x->SetLineStyle(1);
    hbeam_theta_x->GetXaxis()->CenterTitle(); hbeam_theta_x->GetXaxis()->SetTitle("#Theta_{Silicon 3} (Degrees)");

    gPad->SetLogy();
    tree_rm ->Draw("theta_y_s0s1s2*180/acos(-1)>>hbeam_theta_y(90,-90,90)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5&& abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","Nsame");
    auto hbeam_theta_y = (TH1F*)gDirectory->Get("hbeam_theta_y");
    hbeam_theta_y->SetLineColor(4); hbeam_theta_y->SetLineStyle(2);

    auto *leg_s0s1_theta = new TLegend(0.2,0.7,0.4,0.825);
    leg_s0s1_theta->SetHeader(Isotope[iso_id],"C");
    leg_s0s1_theta->AddEntry(hbeam_theta_x,"#Theta_{X}","l");
//    leg_s0s1_theta->AddEntry(hbeam_theta_y,"#Theta_{Y}","l");
    leg_s0s1_theta->SetTextSize(0.04);
    leg_s0s1_theta->SetFillColor(0);
    leg_s0s1_theta->Draw();
    
    c_id++; c_ang->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("(theta_x_s0s1s2*180/acos(-1))>>hbeam_theta_x_pos(90,-90, 90)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","EPN");
    auto hbeam_theta_x_pos = (TH1F*)gDirectory->Get("hbeam_theta_x_pos");
//    hbeam_theta_x_pos->GetYaxis()->SetRangeUser(1e-3,1e4);
    hbeam_theta_x_pos->SetLineColor(4); hbeam_theta_x_pos->SetLineStyle(1);
//    hbeam_theta_x_pos->GetXaxis()->CenterTitle(); hbeam_theta_x_pos->GetXaxis()->SetTitle("#Theta_{Silicon 3} > 0 (Degrees)");

    tree_rm ->Draw("(theta_cm*180/acos(-1))>>htheta_cm(180,-90,90)","A1 && s0_x>-10 && s0_x<30 && s0_y>-20 && s0_y<8 && abs(s0_x-12.35)<2.5 && abs(s1_x-15.4)<2.5 && abs(s0_y+9.14)<2.5 && abs(s1_y+5.6)<2.5","EPN");
    auto htheta_cm = (TH1F*)gDirectory->Get("htheta_cm");
    htheta_cm->SetLineColor(2); htheta_cm->SetLineStyle(1);
//    htheta_cm->GetXaxis()->CenterTitle(); htheta_cm->GetXaxis()->SetTitle("#Theta_{Silicon 3} > 0 (Degrees)");

    hbeam_theta_x_pos->Draw();
    htheta_cm->Draw("same");
    
    auto *leg_theta = new TLegend(0.5,0.7,0.7,0.825);
    leg_theta->SetHeader(Isotope[iso_id],"C");
    leg_theta->AddEntry(hbeam_theta_x_pos,"#Theta_{Lab}","Pl");
    leg_theta->AddEntry(htheta_cm,"#Theta_{CM}","Pl");
    leg_theta->SetTextSize(0.04);
    leg_theta->SetFillColor(0);
    leg_theta->Draw();

//    c_ang  ->SaveAs("figures/RatioMethod_Rev1_"+Isotope[iso_id]+".png");

    return;
    
    // Outgoing fragments
    c_id++; c_ang->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("s2_x>>hs2_x(100,-50,50)","A1_s2 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18");
    auto hs2_x = (TH1F*)gDirectory->Get("hs2_x");
    hs2_x->SetLineColor(1); hs2_x->SetLineStyle(1);
    hs2_x->GetXaxis()->CenterTitle(); hs2_x->GetXaxis()->SetTitle("Position-X (mm)");
    hs2_x->GetYaxis()->CenterTitle(); hs2_x->GetYaxis()->SetTitle("Counts");
    tree_rm ->Draw("s3_x>>hs3_x(100,-50,50)","A1_s3 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18","same");
    auto hs3_x = (TH1F*)gDirectory->Get("hs3_x");
    hs3_x->SetLineColor(1); hs3_x->SetLineStyle(2);
    
    auto *leg_s2s3_x = new TLegend(0.2,0.7,0.4,0.825);
    leg_s2s3_x->SetHeader(Isotope[iso_id],"C");
    leg_s2s3_x->AddEntry(hs2_x,"Si2_x","l");
    leg_s2s3_x->AddEntry(hs3_x,"Si3_x","l");
    leg_s2s3_x->SetTextSize(0.04);
    leg_s2s3_x->SetFillColor(0);
    leg_s2s3_x->Draw();

    c_id++; c_ang->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("s2_y>>hs2_y(100,-50,50)","A1_s2 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18");
    auto hs2_y = (TH1F*)gDirectory->Get("hs2_y");
    hs2_y->SetLineColor(3); hs2_y->SetLineStyle(1);
    hs2_y->GetXaxis()->CenterTitle(); hs2_y->GetXaxis()->SetTitle("Position-Y (mm)");
    tree_rm ->Draw("s3_y>>hs3_y(100,-50,50)","A1_s3 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18","same");
    auto hs3_y = (TH1F*)gDirectory->Get("hs3_y");
    hs3_y->SetLineColor(3); hs3_y->SetLineStyle(2);

    auto *leg_s2s3_y = new TLegend(0.2,0.7,0.4,0.825);
    leg_s2s3_y->SetHeader(Isotope[iso_id],"C");
    leg_s2s3_y->AddEntry(hs2_y,"Si2_y","l");
    leg_s2s3_y->AddEntry(hs3_y,"Si3_y","l");
    leg_s2s3_y->SetTextSize(0.04);
    leg_s2s3_y->SetFillColor(0);
    leg_s2s3_y->Draw();

    c_id++; c_ang->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("theta_x_s2s3*180/acos(-1)>>hscat_theta_x(100,-60,60)","A1_s2 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18");
    auto hscat_theta_x = (TH1F*)gDirectory->Get("hscat_theta_x"); hscat_theta_x->SetLineColor(4); hscat_theta_x->SetLineStyle(1);
    hscat_theta_x->GetXaxis()->CenterTitle(); hscat_theta_x->GetXaxis()->SetTitle("Theta (Degrees)");
    gPad->SetLogy();
    tree_rm ->Draw("theta_y_s2s3*180/acos(-1)>>hscat_theta_y(100,-60,60)","A1_s2 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18","same");
    auto hscat_theta_y = (TH1F*)gDirectory->Get("hscat_theta_y"); hscat_theta_y->SetLineColor(4); hscat_theta_y->SetLineStyle(2);

    auto *leg_s2s3_theta = new TLegend(0.2,0.7,0.4,0.825);
    leg_s2s3_theta->SetHeader(Isotope[iso_id],"C");
    leg_s2s3_theta->AddEntry(hbeam_theta_x,"#Theta_{X}","l");
    leg_s2s3_theta->AddEntry(hbeam_theta_y,"#Theta_{Y}","l");
    leg_s2s3_theta->SetTextSize(0.04);
    leg_s2s3_theta->SetFillColor(0);
    leg_s2s3_theta->Draw();
    
//    c_ang  ->SaveAs("RatioMethod_Kine_"+Isotope[iso_id]+".png");
//    c_ang  ->SaveAs("RatioMethod_Kine_34Al.png");
//    c_ang  ->SaveAs("RatioMethod_Kine_36Si.png");


    // Yield vs. angle
    auto c_yield = new TCanvas("c_yield","c_yield",800,400);
    c_id = 0;
    
    c_yield->Divide(2,1);

    c_id++; c_yield->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("(theta_x_s2s3-theta_x_s0s1)*180/acos(-1)>>hscat_theta_x_real(90,-50,40)","A1 && s0_y<10 && s1_y<10 && s2_y>-18 && s3_y>-18","EP");
    auto hscat_theta_x_real = (TH1F*)gDirectory->Get("hscat_theta_x_real"); hscat_theta_x_real->SetLineColor(2); hscat_theta_x_real->SetLineStyle(1);
    hscat_theta_x_real->GetXaxis()->CenterTitle(); hscat_theta_x_real->GetXaxis()->SetTitle(Isotope[iso_id]+" - #Theta_{Lab} = Theta_scat - Theta_beam (Degrees)");
    hscat_theta_x_real->SetMarkerStyle(20);
    hscat_theta_x_real->SetMarkerSize(0.6);
    hscat_theta_x_real->SetMarkerColor(2);

    c_id++; c_yield->cd(c_id);
    gPad->SetLogy();
    tree_rm ->Draw("(theta_x_s2s3-theta_x_s0s1)*180/acos(-1)>>hscat_theta_x_real_pos(50,-20,30)","A1 && (theta_x_s2s3-theta_x_s0s1)*180/acos(-1)>=-15","EP");
    auto hscat_theta_x_real_pos = (TH1F*)gDirectory->Get("hscat_theta_x_real_pos"); hscat_theta_x_real_pos->SetLineColor(2); hscat_theta_x_real_pos->SetLineStyle(1);
    hscat_theta_x_real_pos->GetXaxis()->CenterTitle(); hscat_theta_x_real_pos->GetXaxis()->SetTitle(Isotope[iso_id]+" - #Theta_{Lab} > -15 (Degrees)");
    hscat_theta_x_real_pos->SetMarkerStyle(20);
    hscat_theta_x_real_pos->SetMarkerSize(0.6);
    hscat_theta_x_real_pos->SetMarkerColor(2);

//    c_id++; c_yield->cd(c_id);
//    gPad->SetLogy();
//
//    tree_rm ->Draw("theta_cm*180/acos(-1)>>hscat_theta_x_real_cm(70,70,77)","A1","EP");
//    auto hscat_theta_x_real_cm = (TH1F*)gDirectory->Get("hscat_theta_x_real_cm");
//    hscat_theta_x_real_cm->SetLineColor(2); hscat_theta_x_real_cm->SetLineStyle(1);
//    hscat_theta_x_real_cm->SetMarkerStyle(20);
//    hscat_theta_x_real_cm->SetMarkerSize(0.5);
//    hscat_theta_x_real_cm->SetMarkerColor(2);
//    hscat_theta_x_real_cm->GetXaxis()->CenterTitle(); hscat_theta_x_real_cm->GetXaxis()->SetTitle("#Theta_{center-of-mass}(Degrees)");
//
//    c_id++; c_yield->cd(c_id);
//    gPad->SetLogy();
//
//    tree_rm ->Draw("theta_cm*180/acos(-1)>>hscat_theta_x_real_cm_right(70,70,77)","A1 && theta_cm*180/acos(-1)<74","EP");
//    auto hscat_theta_x_real_cm_right = (TH1F*)gDirectory->Get("hscat_theta_x_real_cm_right");
//    hscat_theta_x_real_cm_right->SetLineColor(2); hscat_theta_x_real_cm_right->SetLineStyle(1);
//    hscat_theta_x_real_cm_right->SetMarkerStyle(20);
//    hscat_theta_x_real_cm_right->SetMarkerSize(0.5);
//    hscat_theta_x_real_cm_right->SetMarkerColor(2);
//    hscat_theta_x_real_cm_right->GetXaxis()->CenterTitle(); hscat_theta_x_real_cm_right->GetXaxis()->SetTitle("#Theta_{center-of-mass} > 74 (Degrees)");

//    c_yield->SaveAs("RatioMethod_Yield_"+Isotope[iso_id]+".png");
//    c_yield->SaveAs("RatioMethod_Yield_33Mg.png");
//    c_yield->SaveAs("RatioMethod_Yield_34Al.png");
//    c_yield->SaveAs("RatioMethod_Yield_36Si.png");

    return;
}
