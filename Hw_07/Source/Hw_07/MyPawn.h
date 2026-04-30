#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "MyPawn.generated.h"

/**
 * 과제 Hw_07: 직접 제어 Pawn 클래스
 * 엔진 기본 회전 함수(AddControllerYawInput 등)를 사용하지 않고 구현
 */

 // 전방 선언: 컴파일 속도 최적화 및 의존성 최소화
class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class HW_07_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
	// 생성자: 컴포넌트 생성 및 계층 구조 설정
	AMyPawn();

protected:
	// 게임 시작 시 IMC 등록 처리
	virtual void BeginPlay() override;

public:
	// 입력 액션과 함수 바인딩
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** 컴포넌트 구성 (체크리스트 준수) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCapsuleComponent* CapsuleComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USpringArmComponent* SpringArmComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComp;

	/** Enhanced Input 설정 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction;

	/** 이동 및 회전 수치 (프레임 독립성 적용용) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
	float MoveSpeed = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
	float RotationSpeed = 100.f; // Yaw 회전 속도 (A/D 및 마우스 좌우)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
	float LookUpSpeed = 100.f;   // Pitch 회전 속도 (마우스 상하)

private:
	/** 입력 처리 함수 */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	/** 내부 회전 값 누적용 (엔진 기본 함수를 쓰지 않기 위해 직접 관리) */
	float CurrentPitch = 0.f;
};