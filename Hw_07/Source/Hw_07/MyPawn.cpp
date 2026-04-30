#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

AMyPawn::AMyPawn()
{
    // [ ] Physics 설정: 직접 제어를 위해 false 설정 (체크리스트 준수)
    PrimaryActorTick.bCanEverTick = true;

    // [ ] 컴포넌트 추가 및 계층 구조 설정
    CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
    SetRootComponent(CapsuleComp); // 루트 컴포넌트로 설정

    MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetSimulatePhysics(false);

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->TargetArmLength = 400.f;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp);
}

void AMyPawn::BeginPlay()
{
    Super::BeginPlay();

    // IMC 매핑 등록
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // [ ] 액션 바인딩
    if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPawn::Move);
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyPawn::Look);
    }
}

// [ ] 이동 및 회전 로직 구현 (프레임 독립성 적용)
void AMyPawn::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    if (Controller != nullptr)
    {
        // 1. 회전 구현: A/D 입력 시 Pawn의 Yaw를 직접 변경 (AddControllerYawInput 미사용)
        // 이 로직이 들어가야 A/D를 누를 때 몸이 돌면서 카메라가 등 뒤를 유지합니다.
        if (MovementVector.X != 0.f)
        {
            FRotator CurrentRotation = GetActorRotation();
            CurrentRotation.Yaw += MovementVector.X * RotationSpeed * DeltaTime;
            SetActorRotation(CurrentRotation);
        }

        // 2. 이동 구현: W/S 입력 시 전방으로 이동
        if (MovementVector.Y != 0.f)
        {
            // Pawn의 Forward 벡터를 기준으로 로컬 오프셋 적용
            FVector DeltaLocation = FVector(MovementVector.Y * MoveSpeed * DeltaTime, 0.f, 0.f);
            AddActorLocalOffset(DeltaLocation, true);
        }
    }
}

// [ ] 마우스 회전 구현 (Yaw, Pitch 직접 계산)
void AMyPawn::Look(const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    if (Controller != nullptr)
    {
        // 1. Yaw (마우스 좌우): Actor의 회전값을 직접 수정 (기본 함수 미사용)
        FRotator CurrentActorRotation = GetActorRotation();
        CurrentActorRotation.Yaw += LookAxisVector.X * RotationSpeed * DeltaTime;
        SetActorRotation(CurrentActorRotation);

        // 2. Pitch (마우스 상하): SpringArm의 상대 회전값을 직접 수정 (기본 함수 미사용)
        // CurrentPitch 변수에 누적하여 Clamp 처리 (상하 각도 제한)
        CurrentPitch = FMath::Clamp(CurrentPitch + (LookAxisVector.Y * LookUpSpeed * DeltaTime), -60.f, 60.f);
        SpringArmComp->SetRelativeRotation(FRotator(CurrentPitch, 0.f, 0.f));
    }
}