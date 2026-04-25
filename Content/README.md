# Content/

Placeholder. Real assets (`.uasset`, `.umap`) are authored in the UE5 editor.

Planned layout (create in editor as needed):

```
Content/
  Characters/
    BP_KariosCharacter.uasset      (subclass of C++ AKariosCharacter)
  Input/
    IMC_Default.uasset
    IA_Move.uasset
    IA_Look.uasset
    IA_Jump.uasset
    IA_ChakraDash.uasset
    IA_Shunshin.uasset
    IA_Substitution.uasset
    IA_LightAttack.uasset
    IA_HeavyAttack.uasset
    IA_Guard.uasset
    IA_JutsuPrimary.uasset
    IA_JutsuSecondary.uasset
    IA_ThrowKunai.uasset
  Abilities/
    GE_ChakraCost.uasset           (set-by-caller, Attribute.Chakra)
    GE_ChakraRegen.uasset          (infinite, delayed by non-use)
    GE_InitAttributes.uasset       (sets Health/Chakra/Posture/Stamina defaults)
    BP_GA_Substitution.uasset      (subclass of C++ UGA_Substitution)
    BP_GA_ChakraDash.uasset
    BP_GA_Shunshin.uasset
  Maps/
    TestVillage.umap               (vertical slice map)
  Blueprints/
    Core/
      BP_KariosGameMode.uasset     (subclass of C++ AKariosGameMode)
  VFX/
    (Niagara systems for chakra aura, clash, jutsu)
  UI/
    WBP_ChakraSeal.uasset          (diegetic forearm chakra indicator)
```
