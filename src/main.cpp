// Makes reeot_webhang.pkz from the code of the mod and assets/

#include <cstdio>

#include "Resource/RZAnimScene.h"
#include "Resource/RZBinaryData.h"

using namespace PKChunkBuilders;

int main(int argc, char** argv) try {
  const std::string code = argv[1];
  const std::string assets = argv[2];

  PKPackage pak = PKPackage();
  pak.insert(PackageRoot(0, "reeot_webhang", "reeot_pack"));

  for (const char* name :
       {"WebHang_In", "WebHang_Loop", "WebHang_Out", "WebHang_Shot_2099", "WebHang_Shot_Amazing"}) {
    const RZAnimEdit pose = RZAnimScene::Load(assets + "/" + name + ".glb").clip;
    Library(pak, Gen_HAnimLibrary).insert(pose.Build());
    Library(pak, Gen_AnimCueLibrary).insert(pose.BuildCue());
  }

  RZHierarchy skeleton = RZAnimScene::Load(assets + "/WebHang_Loop.glb").skeleton;
  skeleton.name = "SpiderManAmazing[Hi]";
  Library(pak, Gen_HierarchyLibrary).insert(skeleton.Build());

  Library(pak, Gen_BinaryDataLibrary)
      .insert(RZBinaryData::FromFile(code, "reeot_webhang.wasm").Build());

  Link(pak);
  pak.WriteToFile(argv[3], true);
  return 0;
} catch (const std::exception& error) {
  std::puts(error.what());
  return 1;
}
