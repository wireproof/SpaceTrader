#!/usr/bin/env python3
import subprocess,sys,plistlib,shutil,concurrent.futures,zipfile,json
from pathlib import Path
root=Path(__file__).resolve().parent
version=json.loads((root/'version.json').read_text())
mode=sys.argv[1] if len(sys.argv)>1 else 'device'
sdk='iphonesimulator' if mode=='simulator' else 'iphoneos'
target='arm64-apple-ios16.0'+('-simulator' if mode=='simulator' else '')
path=subprocess.check_output(['xcrun','--sdk',sdk,'--show-sdk-path'],text=True).strip()
build=root/'build'/mode;build.mkdir(parents=True,exist_ok=True)
app=build/'Payload'/'SpaceTrader.app';app.mkdir(parents=True,exist_ok=True)
flags=['xcrun','clang','-target',target,'-isysroot',path,'-std=gnu99','-O1','-g','-DBPP8','-Wno-implicit-int','-Wno-implicit-function-declaration','-Wno-int-conversion','-Wno-pointer-sign','-I',str(root/'compat'),'-I',str(root/'Game')]
sources=[p for p in (root/'Game').glob('*.c') if p.name!='SetField.c']+[root/'Runtime.m']
def compile(p):
 obj=build/(p.stem+'.o');r=subprocess.run(flags+(['-fobjc-arc'] if p.suffix=='.m' else [])+['-c',str(p),'-o',str(obj)],capture_output=True,text=True)
 (build/(p.stem+'.log')).write_text(r.stderr)
 if r.returncode:print(r.stderr);raise RuntimeError(p)
 return str(obj)
objects=list(concurrent.futures.ThreadPoolExecutor(8).map(compile,sources))
subprocess.run(flags+objects+['-framework','UIKit','-framework','Foundation','-framework','CoreGraphics','-framework','QuartzCore','-o',str(app/'SpaceTrader')],check=True)
for p in (root/'Resources').iterdir():shutil.copy2(p,app/p.name)
# Approved WireMESH artwork is primary; existing alternate artwork is preserved.
for size in [120,152,167,180]:
 subprocess.run(['sips','-z',str(size),str(size),str(root.parent/'artwork/app-icon-remastered/SpaceTrader-WireMESH-Approved.png'),'--out',str(app/f'AppIcon{size}.png')],check=True,stdout=subprocess.DEVNULL)

info=dict(CFBundleExecutable='SpaceTrader',CFBundleIdentifier=version['bundle_id'],CFBundleName='Space Trader',CFBundleDisplayName='Space Trader',CFBundleVersion=str(version['build']),CFBundleShortVersionString=version['version'],CFBundlePackageType='APPL',MinimumOSVersion='16.0',LSRequiresIPhoneOS=True,UIDeviceFamily=[1,2],UILaunchScreen={},UIStatusBarStyle='UIStatusBarStyleDefault',UISupportedInterfaceOrientations=['UIInterfaceOrientationPortrait','UIInterfaceOrientationLandscapeLeft','UIInterfaceOrientationLandscapeRight'],UIRequiresFullScreen=False,CFBundleIcons={'CFBundlePrimaryIcon':{'CFBundleIconFiles':['AppIcon120','AppIcon180']}},LSSupportsOpeningDocumentsInPlace=True,UIFileSharingEnabled=True,ITSAppUsesNonExemptEncryption=False)
info['UIApplicationSceneManifest']={'UIApplicationSupportsMultipleScenes':False,'UISceneConfigurations':{'UIWindowSceneSessionRoleApplication':[{'UISceneConfigurationName':'Space Trader','UISceneDelegateClassName':'STClassicSceneDelegate'}]}}
info['CFBundleIcons~ipad']={'CFBundlePrimaryIcon':{'CFBundleIconFiles':['AppIcon120','AppIcon152','AppIcon167','AppIcon180']}}
# Loose icon resources are used by this clang-based build (no Xcode asset catalog).
icons=json.loads((root/'app-icons.json').read_text())
alternates={}
for icon in icons:
 if not icon['name']:continue
 source=root.parent/icon['source'];prefix='STIcon'+icon['name']
 for suffix,size in [('60@2x',120),('60@3x',180),('76',76),('76@2x',152),('83.5@2x',167)]:
  subprocess.run(['sips','-z',str(size),str(size),str(source),'--out',str(app/(prefix+suffix+'.png'))],check=True,stdout=subprocess.DEVNULL)
 alternates[icon['name']]={'CFBundleIconFiles':[prefix+'60',prefix+'76',prefix+'83.5'],'UIPrerenderedIcon':True}
info['CFBundleIcons']['CFBundleAlternateIcons']=alternates
info['CFBundleIcons~ipad']['CFBundleAlternateIcons']=alternates
(app/'app-icons.json').write_text(json.dumps([{k:v for k,v in x.items() if k!='source'} for x in icons]))
(app/'Info.plist').write_bytes(plistlib.dumps(info))
subprocess.run(['codesign','--force','--sign','-','--timestamp=none',str(app)],check=True)
if mode!='simulator':
 sdk_version=subprocess.check_output(['xcrun','--sdk',sdk,'--show-sdk-version'],text=True).strip()
 ipa=root.parent/f"SpaceTrader-{version['version']}-build{version['build']}-iOS{sdk_version}.ipa"
 with zipfile.ZipFile(ipa,'w',zipfile.ZIP_DEFLATED) as z:
  for p in app.rglob('*'):
   if p.is_file():z.write(p,p.relative_to(build))
 print(ipa)
print(app)
