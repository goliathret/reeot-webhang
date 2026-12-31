// Takes the poses of the hang out of the packages of the game

#include <cstdio>

#include "BaseUtils/BUCRC.h"
#include "Package/PKChunkBuilders.h"
#include "Resource/RZAnimScene.h"

namespace {

bool IsLeftArm(const RZHierarchy& skeleton, uint32_t bone) {
  const uint32_t shoulder = BUCRC().Generate("Bone_Shoulder_L");
  uint32_t at = 0;
  while (at < skeleton.bones.size() && skeleton.bones[at].crc != bone) {
    ++at;
  }
  while (at < skeleton.bones.size() && skeleton.bones[at].crc != shoulder) {
    at = skeleton.bones[at].parent;
  }
  return at < skeleton.bones.size();
}

}  // namespace

int main(int argc, char** argv) try {
  const std::string data = std::string(argv[1]) + "/";
  const std::string assets = std::string(argv[2]) + "/";

  PKPackage gameplay;
  gameplay.ReadFromFile(data + "BaseGameplay.pkz");
  RZAnimScene scene;
  scene.skeleton = RZHierarchy::Load(
      *PKChunkBuilders::FindResource(gameplay,
                                     [](const CMChunkResourceHeader& header) {
                                       return header.GetName() == "SpiderManAmazing[Hi]" &&
                                              header.GetRawResourceType() ==
                                                  kCMResourceType_Hierarchy;
                                     }),
      false);

  // In the game he looks to his back, so the pose gets half a turn
  const auto turn = [&](const PKPackage& pak, uint32_t clip, const char* name, float from,
                        float to) {
    scene.clip = RZAnimEdit::Load(pak, clip);
    scene.clip.TurnBone(scene.skeleton, BUCRC().Generate("Ctrl_Master"), {0, 1, 0}, from, to);
    scene.clip.Rename(name);
    scene.Save(assets + name + ".glb");
  };
  PKPackage hero;
  hero.ReadFromFile(data + "BaseHero.pkz");
  turn(hero, 0x1B87015C, "WebHang_In", 0, 180);
  turn(hero, 0xDB9DC9D5, "WebHang_Loop", 180, 180);
  turn(hero, 0x5A047951, "WebHang_Out", 180, 0);

  // Of the shots only the free arm, the rest of him goes on with the hang
  const auto cut = [&](const char* package, uint32_t clip, const char* name) {
    PKPackage pak;
    pak.ReadFromFile(data + package);
    scene.clip = RZAnimEdit::Load(pak, clip);
    scene.clip.KeepBones([&](uint32_t bone) { return IsLeftArm(scene.skeleton, bone); });
    scene.clip.Rename(name);
    scene.Save(assets + name + ".glb");
  };
  cut("BaseAmazing.pkz", 0x70339264, "WebHang_Shot_Amazing");
  cut("Base2099.pkz", 0x9F4482EC, "WebHang_Shot_2099");
  return 0;
} catch (const std::exception& error) {
  std::puts(error.what());
  return 1;
}
