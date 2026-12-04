// Copyright (c) 2026 Douglas Mendes Carmona All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Types/FPCharacterGeneratorTypes.h"
#include "FPCharacterGeneratorWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEntityCreatedSignature);

UCLASS(Blueprintable, BlueprintType)
class FIRSTPERSONCHARACTERGENERATOR_API UFPCharacterGeneratorWidgetController : public UObject
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category="First person character generator")
	void CreateEntity(UPARAM(ref) FFPCharacterGeneratorMetadata& Metadata);
	
	UFUNCTION(BlueprintPure, Category="First person character generator")
	bool IsLiveCodingEnabled() const;
	
	UFUNCTION(BlueprintPure, Category="First person character generator")
	bool ProjectHasCodeFiles() const;
	
	UPROPERTY(BlueprintAssignable)
	FOnEntityCreatedSignature OnEntityCreatedDelegate;
};
