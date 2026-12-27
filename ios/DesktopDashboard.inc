// Shared desktop-style overview, backed by the original game state and actions.
static int pendingForm=0,pendingControl=0;
static BOOL nativePortInfo=NO,nativeCrewFocus=NO;
static BOOL tradeProfitMode=NO;
static void nativePortAction(int);

static void dashboardRoute(int menu,int form,int control){pendingForm=form;pendingControl=control;nativeMenu(menu);}
static void dashboardSelect(int system){dashboardTarget=system;dirty=YES;}
static UIView* dashboardPanel(UIView*p,NSString*title,CGRect f){UIView*v=nativeCard(p,f);nativeLabel(v,title,CGRectMake(12,8,f.size.width-24,24),YES);return v;}
static void dashboardSystem(UIView*p,CGRect f,int system,BOOL target){UIView*panel=dashboardPanel(p,target?@"Target System":@"System Info",f);UIScrollView*v=[UIScrollView new];v.tag=41002;v.frame=CGRectMake(0,34,f.size.width,MAX(40,f.size.height-92));[panel addSubview:v];if(system<0){nativeLabel(v,@"Select a nearby system to compare it with your current port.",CGRectMake(12,8,f.size.width-24,80),NO);return;}SOLARSYSTEM s=SolarSystem[system];NSArray*names=@[@"Name",@"Size",@"Tech Level",@"Government",@"Resources",@"Police",@"Pirates"];NSArray*values=@[str(SolarSystemName[s.NameIndex]),str(SystemSize[s.Size]),str(TechLevel[s.TechLevel]),str(Politics[s.Politics].Name),str(SpecialResources[s.SpecialResources]),str(Activity[Politics[s.Politics].StrengthPolice]),str(Activity[Politics[s.Politics].StrengthPirates])];CGFloat end=systemStatTiles(v,names,values,8,f.size.width);if(target){iconLabel(v,[NSString stringWithFormat:@"Distance: %ld pc",RealDistance(CURSYSTEM,s)],@"location.fill",CGRectMake(12,end,f.size.width-24,28),NO);end+=32;UIButton*course=nativeButton(panel,@"Review Course",CGRectMake(8,f.size.height-52,f.size.width-16,44),^{WarpSystem=system;CurForm=ExecuteWarpForm;FrmGotoForm(CurForm);});course.tag=29000;}else{CGFloat bw=(f.size.width-32)/3;NSArray*t=@[@"News",@"Special",@"Crew"];int controls[]={SystemInformationNewsButton,SystemInformationSpecialButton,SystemInformationMercenaryForHireButton};for(int i=0;i<3;i++){int c=controls[i];UIButton*b=nativeButton(panel,t[i],CGRectMake(8+i*(bw+8),f.size.height-52,bw,44),^{nativePortAction(c);});b.titleLabel.numberOfLines=1;b.titleLabel.adjustsFontSizeToFitWidth=YES;b.titleLabel.minimumScaleFactor=.75;}}v.contentSize=CGSizeMake(f.size.width,end);}
static void shipMeter(UIView*,NSString*,CGFloat,CGFloat,CGFloat,CGFloat,UIColor*,BOOL);
static void cargoArtwork(UIView*p,int index,CGRect f){UIImageView*im=[[UIImageView alloc]initWithImage:[UIImage imageNamed:[NSString stringWithFormat:@"cargo-hd-%d",index]]];im.frame=f;im.contentMode=UIViewContentModeScaleAspectFit;im.isAccessibilityElement=NO;im.tag=44000+index;[p addSubview:im];}
extern long NativeAveragePrice(int good,int system);
static BOOL tradeReachable(int system){return system>=0&&system<MAXSOLARSYSTEM&&system!=COMMANDER.CurSystem&&RealDistance(CURSYSTEM,SolarSystem[system])>0&&RealDistance(CURSYSTEM,SolarSystem[system])<=GetFuel();}
static int tradeDestination(int from,int direction){int start=from>=0&&from<MAXSOLARSYSTEM?from:COMMANDER.CurSystem;for(int step=1;step<=MAXSOLARSYSTEM;step++){int i=(start+direction*step+MAXSOLARSYSTEM*2)%MAXSOLARSYSTEM;if(tradeReachable(i))return i;}return -1;}
static BOOL tradeBuyProfit(int good,int target){return tradeReachable(target)&&BuyPrice[good]>0&&CURSYSTEM.Qty[good]>0&&NativeAveragePrice(good,target)>BuyPrice[good];}
static BOOL tradeSellProfit(int good){return Ship.Cargo[good]>0&&SellPrice[good]>0&&(long long)SellPrice[good]*Ship.Cargo[good]>BuyingPrice[good];}
// Both directions stay visible; route actions through the original cargo forms.
static void dashboardMarket(UIView*p,CGRect f){
 UIView*panel=nativeCard(p,f);CGFloat w=f.size.width;
 // Three gold coins accompany the left-aligned balance.
 UIView*coins=[UIView new];coins.frame=CGRectMake(16,10,30,30);coins.isAccessibilityElement=NO;[panel addSubview:coins];
 for(int i=0;i<3;i++){UIView*coin=[UIView new];coin.frame=i==0?CGRectMake(7,0,16,16):CGRectMake((i-1)*14,13,16,16);coin.layer.cornerRadius=8;coin.layer.shadowColor=UIColor.blackColor.CGColor;coin.layer.shadowOpacity=.28;coin.layer.shadowRadius=1;coin.layer.shadowOffset=CGSizeMake(0,1);CAGradientLayer*g=[CAGradientLayer layer];g.frame=coin.bounds;g.cornerRadius=8;g.colors=@[(id)[UIColor colorWithRed:1 green:.91 blue:.50 alpha:1].CGColor,(id)[UIColor colorWithRed:.91 green:.63 blue:.10 alpha:1].CGColor,(id)[UIColor colorWithRed:.61 green:.35 blue:.03 alpha:1].CGColor];g.startPoint=CGPointMake(0,0);g.endPoint=CGPointMake(1,1);g.borderWidth=.8;g.borderColor=[UIColor colorWithRed:.72 green:.46 blue:.06 alpha:1].CGColor;[coin.layer addSublayer:g];CAShapeLayer*rim=[CAShapeLayer layer];rim.path=[UIBezierPath bezierPathWithOvalInRect:CGRectMake(2,2,12,12)].CGPath;rim.fillColor=UIColor.clearColor.CGColor;rim.strokeColor=[UIColor colorWithRed:1 green:.87 blue:.35 alpha:1].CGColor;rim.lineWidth=.6;[coin.layer addSublayer:rim];UILabel*stamp=nativeLabel(coin,@"$",CGRectMake(0,1,16,14),YES);stamp.font=[UIFont systemFontOfSize:10 weight:UIFontWeightBold];stamp.textColor=[UIColor colorWithRed:.55 green:.32 blue:.03 alpha:1];[coins addSubview:coin];}
 UILabel*money=nativeLabel(panel,[NSString stringWithFormat:@"%ld",Credits],CGRectMake(54,8,MAX(54,w-238),36),YES);money.font=[UIFont systemFontOfSize:26 weight:UIFontWeightBold];money.textAlignment=NSTextAlignmentLeft;money.numberOfLines=1;money.tag=49001;
 if(!tradeReachable(dashboardTarget))dashboardTarget=tradeDestination(COMMANDER.CurSystem,1);
 int target=dashboardTarget;CGFloat center=w/2;
 if(!usesSideNavigation())for(int direction=-1;direction<=1;direction+=2){UIButton*b=nativeButton(panel,direction<0?@"‹":@"›",CGRectMake(direction<0?12:w-56,48,44,40),^{dashboardSelect(tradeDestination(dashboardTarget,direction));});b.tag=49100+(direction>0);b.accessibilityLabel=direction<0?@"Previous Reachable System":@"Next Reachable System";b.enabled=target>=0;}
 UIButton*warp=nativeButton(panel,@"Warp",CGRectMake(w-92,6,80,40),^{if(!dialogDepth&&!events.count&&!controller.presentedViewController&&tradeReachable(dashboardTarget)){WarpSystem=dashboardTarget;DoWarp(false);dirty=YES;}});warp.tag=49102;warp.enabled=target>=0;
 UIButton*mode=nativeButton(panel,tradeProfitMode?@"Profit":@"Cost",CGRectMake(w-176,6,76,40),^{tradeProfitMode=!tradeProfitMode;dirty=YES;});mode.tag=49104;mode.accessibilityLabel=@"Price Display";mode.accessibilityValue=tradeProfitMode?@"Profit per unit":@"Cost per unit";
 NSString*route=target>=0?[NSString stringWithFormat:@"%@ · %ld pc\n%@",str(SolarSystemName[SolarSystem[target].NameIndex]),RealDistance(CURSYSTEM,SolarSystem[target]),tradeProfitMode?@"Profit cr/unit · Buy estimated, Sell vs paid":@"Prices/unit · Bold = estimated profit"]:@"No Systems Within Current Fuel Range";
 UILabel*destination=nativeLabel(panel,route,CGRectMake(usesSideNavigation()?12:60,48,w-(usesSideNavigation()?24:120),38),NO);destination.font=[UIFont systemFontOfSize:13];destination.textColor=UIColor.secondaryLabelColor;destination.tag=49103;
 shipMeter(panel,@"Cargo Bays",FilledCargoBays(),TotalCargoBays(),92,w,UIColor.systemOrangeColor,YES);
 // One compact list scrolls; wide rows keep the actions beside commodity details.
 UIScrollView*v=[UIScrollView new];v.tag=41001;v.alwaysBounceVertical=NO;v.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;v.directionalLockEnabled=YES;v.frame=CGRectMake(0,146,w,MAX(48,f.size.height-154));[panel addSubview:v];
 CGFloat gap=1,tileW=w-24;BOOL wide=tileW>=520;CGFloat tileH=wide?76:120;
 v.contentSize=CGSizeMake(w,MAXTRADEITEM*(tileH+gap)+8);
 for(int i=0;i<MAXTRADEITEM;i++){
  UIView*tile=[UIView new];tile.frame=CGRectMake(12,i*(tileH+gap),tileW,tileH);[v addSubview:tile];tile.tag=49500+i;
  cargoArtwork(tile,i,CGRectMake(4,8,44,44));
  CGFloat textW=wide?tileW*.42-60:tileW-64;
  UILabel*name=nativeLabel(tile,str(Tradeitem[i].Name),CGRectMake(58,4,textW,22),YES);name.textAlignment=NSTextAlignmentLeft;name.font=[UIFont systemFontOfSize:15 weight:UIFontWeightSemibold];name.numberOfLines=1;
  UILabel*stock=nativeLabel(tile,[NSString stringWithFormat:@"%d aboard · %d available",Ship.Cargo[i],CURSYSTEM.Qty[i]],CGRectMake(58,28,textW,28),NO);stock.textAlignment=NSTextAlignmentLeft;stock.font=[UIFont systemFontOfSize:12];stock.textColor=UIColor.secondaryLabelColor;
  UIView*separator=[UIView new];separator.frame=CGRectMake(4,tileH-1,tileW-8,.5);separator.backgroundColor=UIColor.separatorColor;[tile addSubview:separator];
  CGFloat actionX=wide?tileW*.44:4,actionW=(tileW-actionX-12)/2;
  for(int side=0;side<2;side++){
   BOOL buy=side==0;long price=buy?BuyPrice[i]:SellPrice[i];int all=(buy?BuyCargoAll0Button:SellCargoAll0Button)+i;
   int menu=buy?MenuCommandBuyCargo:MenuCommandSellCargo,form=buy?BuyCargoForm:SellCargoForm;
   NSString*value=price>0?[NSString stringWithFormat:@"%ld cr / unit",price]:(buy?@"No Stock":@"Not Traded Here");
   if(tradeProfitMode&&price>0){if(buy&&tradeReachable(target))value=[NSString stringWithFormat:@"%+ld cr / unit",NativeAveragePrice(i,target)-price];else if(!buy&&Ship.Cargo[i]>0)value=[NSString stringWithFormat:@"%+.1f cr / unit",price-BuyingPrice[i]/(double)Ship.Cargo[i]];else value=@"— cr / unit";}
   UIButton*b=nativeButton(tile,buy?@"Buy All":@"Sell All",CGRectMake(actionX+side*(actionW+8),wide?14:66,actionW,44),^{dashboardRoute(menu,form,all);});b.tag=30000+all;
   b.enabled=price>0&&(buy?(CURSYSTEM.Qty[i]>0&&FilledCargoBays()<TotalCargoBays()&&Credits>=price):Ship.Cargo[i]>0);
   UIButtonConfiguration*c=[b.configuration copy];c.subtitle=value;c.titleAlignment=UIButtonConfigurationTitleAlignmentCenter;c.titlePadding=2;c.contentInsets=NSDirectionalEdgeInsetsMake(4,4,4,4);
   BOOL profitable=buy?tradeBuyProfit(i,target):tradeSellProfit(i);
   c.titleTextAttributesTransformer=^NSDictionary*(NSDictionary*a){NSMutableDictionary*d=[a mutableCopy];d[NSFontAttributeName]=[UIFont systemFontOfSize:14 weight:profitable?UIFontWeightBold:UIFontWeightSemibold];return d;};
   c.subtitleTextAttributesTransformer=^NSDictionary*(NSDictionary*a){NSMutableDictionary*d=[a mutableCopy];d[NSFontAttributeName]=[UIFont systemFontOfSize:11 weight:profitable?UIFontWeightSemibold:UIFontWeightRegular];return d;};
   if(profitable&&b.enabled){c.baseForegroundColor=wireTheme()?UIColor.blackColor:UIColor.whiteColor;c.background.backgroundColor=wireTheme()?[UIColor colorWithRed:.63 green:.94 blue:.24 alpha:1]:[UIColor colorWithRed:0 green:.32 blue:.67 alpha:1];}
   b.configuration=c;b.accessibilityLabel=[NSString stringWithFormat:@"%@ %@",buy?@"Buy All":@"Sell All",str(Tradeitem[i].Name)];b.accessibilityValue=value;
   b.accessibilityHint=buy?@"Buys as many as credits, cargo space, and market stock allow":@"Sells all aboard at the current port";
  }
 }
}

static void dashboardDock(UIView*p,CGRect f){UIView*v=dashboardPanel(p,@"Dock & shipyard",f);nativeLabel(v,[NSString stringWithFormat:@"%@ • Fuel %d • Hull %ld%%",str(Shiptype[Ship.Type].Name),Ship.Fuel,GetHullStrength()>0?Ship.Hull*100/GetHullStrength():0],CGRectMake(12,38,f.size.width-24,38),NO).font=[UIFont systemFontOfSize:15];NSArray*t=@[@"Refuel",@"Repair",@"Ships",@"Equipment"];int ids[]={ShipYardFullTankButton,ShipYardFullRepairsButton,ShipYardShipInformationButton,0};for(int i=0;i<4;i++){int c=ids[i];nativeButton(v,t[i],CGRectMake(10+(i%2)*(f.size.width-20)/2,84+(i/2)*50,(f.size.width-28)/2,44),^{if(c)dashboardRoute(MenuCommandShipYard,ShipYardForm,c);else nativeMenu(MenuCommandBuyEquipment);});}}
static void shipMeter(UIView*p,NSString*title,CGFloat value,CGFloat capacity,CGFloat y,CGFloat w,UIColor*color,BOOL segments){
 CGFloat ratio=capacity>0?MAX(0,MIN(1,value/capacity)):0;NSString*symbol=nativeSymbol(title);if(symbol)nativeGlyph(p,symbol,CGRectMake(16,y+5,16,16),color);NSString*caption=[title isEqualToString:@"Crew quarters"]?@"Crew":title;BOOL split=![title isEqual:@"Debt"];
 if(split){UILabel*label=nativeLabel(p,caption,CGRectMake(symbol?40:16,y,w*.42-(symbol?40:16),26),YES);label.textAlignment=NSTextAlignmentLeft;label.font=[UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];nativeLabel(p,[NSString stringWithFormat:@"%.0f / %.0f",value,capacity],CGRectMake(w*.35,y,w*.30,26),YES).font=label.font;}
 else nativeLabel(p,[NSString stringWithFormat:@"%@  %.0f / %.0f",caption,value,capacity],CGRectMake(symbol?40:16,y,w-(symbol?56:32),26),YES).font=[UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];
 if(segments){int count=MAX(1,(int)capacity),columns=count;int rows=1;UIView*group=[UIView new];group.frame=CGRectMake(16,y+30,w-32,rows*16-4);group.isAccessibilityElement=YES;group.accessibilityLabel=title;group.accessibilityValue=[NSString stringWithFormat:@"%.0f of %.0f",value,capacity];[p addSubview:group];CGFloat gap=2,cw=(w-32-gap*(columns-1))/columns;for(int i=0;i<count;i++){UIView*v=[UIView new];v.frame=CGRectMake((i%columns)*(cw+gap),(i/columns)*16,cw,12);v.layer.cornerRadius=2;v.backgroundColor=i<value?color:UIColor.tertiarySystemFillColor;[group addSubview:v];}}

 else {UIView*bar=[UIView new];bar.frame=CGRectMake(16,y+32,w-32,10);bar.layer.cornerRadius=5;bar.clipsToBounds=YES;bar.backgroundColor=UIColor.tertiarySystemFillColor;UIView*fill=[UIView new];fill.frame=CGRectMake(0,0,(w-32)*ratio,10);fill.backgroundColor=color;[bar addSubview:fill];bar.isAccessibilityElement=YES;bar.accessibilityLabel=title;bar.accessibilityValue=[NSString stringWithFormat:@"%.0f of %.0f",value,capacity];[p addSubview:bar];}
}
static int occupiedSlots(const int*,int);
static void shipyardCard(UIView*p,CGRect f){UIView*card=nativeCard(p,f);CGFloat trim=MIN(94,MAX(0,674-f.size.height));
 CGFloat artTrim=MIN(38,trim),step=56-(trim-artTrim)/7;
 CGFloat first=178-artTrim;
 CGFloat w=f.size.width;UIImageView*art=[[UIImageView alloc]initWithImage:hdShip(Ship.Type)];art.contentMode=UIViewContentModeScaleAspectFit;art.frame=CGRectMake((w-MIN(220,w-48))/2,8,MIN(220,w-48),130-artTrim);[card addSubview:art];nativeLabel(card,str(Shiptype[Ship.Type].Name),CGRectMake(16,140-artTrim,w-32,30),YES).font=[UIFont systemFontOfSize:24 weight:UIFontWeightSemibold];
 shipMeter(card,@"Crew quarters",occupiedSlots(Ship.Crew,Shiptype[Ship.Type].CrewQuarters),Shiptype[Ship.Type].CrewQuarters,first+0*step,w,UIColor.systemTealColor,YES);
 shipMeter(card,@"Fuel",GetFuel(),GetFuelTanks(),first+1*step,w,UIColor.systemBlueColor,NO);shipMeter(card,@"Hull",Ship.Hull,GetHullStrength(),first+2*step,w,UIColor.systemGreenColor,NO);shipMeter(card,@"Cargo Bays",FilledCargoBays(),TotalCargoBays(),first+6*step,w,UIColor.systemOrangeColor,YES);
 shipMeter(card,@"Weapons",occupiedSlots(Ship.Weapon,Shiptype[Ship.Type].WeaponSlots),Shiptype[Ship.Type].WeaponSlots,first+3*step,w,UIColor.systemRedColor,YES);shipMeter(card,@"Shields",occupiedSlots(Ship.Shield,Shiptype[Ship.Type].ShieldSlots),Shiptype[Ship.Type].ShieldSlots,first+4*step,w,UIColor.systemBlueColor,YES);shipMeter(card,@"Gadgets",occupiedSlots(Ship.Gadget,Shiptype[Ship.Type].GadgetSlots),Shiptype[Ship.Type].GadgetSlots,first+5*step,w,UIColor.systemPurpleColor,YES);
 NSArray*t=@[@"Refuel",@"Repair",@"Browse Ships",@"Equipment"];int ids[]={ShipYardFullTankButton,ShipYardFullRepairsButton,ShipYardShipInformationButton,0};CGFloat bw=(w-40)/2;for(int i=0;i<4;i++){int c=ids[i];nativeButton(card,t[i],CGRectMake(16+(i%2)*(bw+8),570-trim+(i/2)*48,bw,44),^{if(c)dashboardRoute(MenuCommandShipYard,ShipYardForm,c);else nativeMenu(MenuCommandBuyEquipment);});}}
static void portraitDock(CGFloat x,CGFloat y,CGFloat w){shipyardCard(nativeSurface,CGRectMake(x,y,w,406));}
static int occupiedSlots(const int*slots,int capacity){int n=0;for(int i=0;i<capacity;i++)if(slots[i]>=0)n++;return n;}
static void shipSlots(UIView*p,CGRect f){UIView*v=dashboardPanel(p,@"Equipment",f);v.tag=43001;CGFloat w=f.size.width;
 nativeButton(v,@"Manage Equipment",CGRectMake(16,f.size.height-56,w-32,40),^{nativeMenu(MenuCommandBuyEquipment);});}
static void nativeYard(CGFloat width,CGFloat height){CGFloat w=width-24;nativeLabel(nativeSurface,@"Shipyard",CGRectMake(12,8,w,40),YES).font=[UIFont systemFontOfSize:28 weight:UIFontWeightBold];BOOL wide=width>=700;CGFloat cw=wide?w*.56:w;shipyardCard(nativeSurface,CGRectMake(12,56,cw,406));shipSlots(nativeSurface,wide?CGRectMake(24+cw,56,w-cw-12,406):CGRectMake(12,474,w,252));nativeSurface.contentSize=CGSizeMake(width,MAX(height,wide?474:738));}
static void dashboardTargetPanel(CGRect f){UIScrollView*scroll=[UIScrollView new];scroll.tag=41003;scroll.frame=f;scroll.layer.cornerRadius=16;scroll.clipsToBounds=YES;scroll.backgroundColor=UIColor.secondarySystemGroupedBackgroundColor;[nativeSurface addSubview:scroll];CGFloat h=dashboardTarget<0?110:310;dashboardSystem(scroll,CGRectMake(0,0,f.size.width,h),dashboardTarget,YES);scroll.contentSize=CGSizeMake(f.size.width,h);}
static void dashboardRender(CGFloat width,CGFloat height){
 if(active->id==ShipYardForm){nativeYard(width,height);return;}
 CGFloat w=width-24;
 // The outer surface is a stationary host on Trade, not a second scroll view.
 nativeSurface.scrollEnabled=NO;nativeSurface.alwaysBounceVertical=NO;nativeSurface.showsVerticalScrollIndicator=NO;nativeSurface.contentOffset=CGPointZero;
 CGFloat usable=MAX(180,height-nativeSurface.contentInset.bottom-8);
 dashboardMarket(nativeSurface,CGRectMake(12,8,w,usable));
 nativeSurface.contentSize=CGSizeMake(width,MAX(0,height-nativeSurface.contentInset.bottom));
}
