// Fill out your copyright notice in the Description page of Project Settings.


#include "ToonTanksPlayerController.h"

#include "Kismet/GameplayStatics.h"
#include "Sound/SoundCue.h"
#include "Components/AudioComponent.h"

AToonTanksPlayerController::AToonTanksPlayerController()
{
	BackgroundAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("BackgroundAudioComponent"));
	BackgroundAudioComponent->bAutoActivate = false;
}

void AToonTanksPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (BackgroundMusicCue)
	{
		BackgroundAudioComponent->SetSound(BackgroundMusicCue);
		BackgroundAudioComponent->bIsMusic = true;
	}
}

void AToonTanksPlayerController::SetPlayerEnabledState(bool bPlayerEnabled)
{
	if (bPlayerEnabled)
	{
		GetPawn()->EnableInput(this);

		if (BackgroundAudioComponent && BackgroundMusicCue)
		{
			if (!BackgroundAudioComponent->IsPlaying())
			{
				BackgroundAudioComponent->Play();
			}
		}
	}
	else
	{
		GetPawn()->DisableInput(this);

		if (BackgroundAudioComponent && BackgroundAudioComponent->IsPlaying())
		{
			BackgroundAudioComponent->Stop();
		}
	}

	bShowMouseCursor = bPlayerEnabled;
}


