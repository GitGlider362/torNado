#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TornadoCharacter.generated.h"

UCLASS()
class TORNADO_API ATornadoCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ATornadoCharacter();
    virtual void BeginPlay() override;

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<class UCameraComponent> FirstPersonCamera;
};
