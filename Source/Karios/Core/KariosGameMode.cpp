#include "Core/KariosGameMode.h"
#include "Character/KariosCharacter.h"

AKariosGameMode::AKariosGameMode()
{
	DefaultPawnClass = AKariosCharacter::StaticClass();
}
