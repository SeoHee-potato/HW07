// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameMode.h"
#include "Mypawn.h"

AMyGameMode::AMyGameMode()
{
	DefaultPawnClass = AMyPawn::StaticClass();
}
