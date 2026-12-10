# HoloCure Clone Project

WinAPI와 C++를 기반으로 제작한 HoloCure 클론 프로젝트입니다. 기존 게임은 GDI로 화면을 그리는 구조로 시작했습니다.

게임 루프, Scene 관리, Object Pool, Signal(Event) 시스템 등을 직접 구현하며
게임 프레임워크 구조와 객체 생명주기 관리에 대한 이해를 목표로 진행하였습니다.

현재는 기존 게임의 구조와 동작을 바탕으로 DirectX 11 기반 자체 엔진으로 이전하고 있습니다. DirectX 11 버전은 기존 프로젝트와 별도로 처음부터 새 게임을 만든 것이 아니라, 렌더링과 객체 관리 구조를 이전·확장하는 마이그레이션 작업입니다.

## 다운로드
[Build 다운로드](https://drive.google.com/file/d/1qKckA-NJJvaVsjAXRsKR4nM3RGliKfvj/view?usp=sharing)

## 주요 목표

- WinAPI 기반 게임 프레임워크 제작
- Scene 기반 객체 관리
- Object Pool 구현
- Signal(Event) 시스템 구현
- UI Framework 제작
- 기존 게임을 DirectX 11 기반 엔진으로 이전하며 렌더링 및 객체 관리 구조 개선

## 기술 스택

- C++
- WinAPI
- GDI (기존 렌더링 및 한글 텍스트 비트맵 생성)
- Direct3D 11
- HLSL
- DirectXMath
- DirectXTex


## 디자인 패턴

- Singleton
- Observer Pattern
- Component Pattern
- Object Pooling

## 프로젝트 구조

![현재 DirectX 11 구조](./p1/이미지%20작업파일/ReadMe_Image/HoloCureClone_DX11_Architecture.svg)

아래 그림은 기존 WinAPI/GDI 버전

![구조도 이미지(main)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-메인%20구조도.drawio.png)

## DirectX 11 마이그레이션

기존 WinAPI/GDI 게임의 동작과 객체 구조를 바탕으로 렌더링 경로를 Direct3D 11로 옮기고, 엔진 리소스와 컴포넌트 구조를 정리하고 있습니다.

### 렌더링 파이프라인

- `Graphics`에서 Direct3D 11 디바이스, 디바이스 컨텍스트, 스왑 체인, 렌더 타깃, 뷰포트를 초기화합니다.
- 입력 레이아웃과 정점·인덱스 버퍼를 생성하고, `Pipeline`이 IA, VS, RS, PS, OM 단계를 설정해 인덱스 기반으로 메시를 그립니다.
- 정점 셰이더와 픽셀 셰이더는 HLSL로 작성합니다. 현재 실행 경로는 `D3DCompileFromFile`로 HLSL을 컴파일합니다.
- 텍스처 리소스의 일부 영역을 Sprite로 정의해 렌더링하며, 애니메이션 컴포넌트는 현재 키프레임의 텍스처 영역과 크기를 렌더링 경로에 전달합니다.

### Transform, Camera, Scene 및 컴포넌트

- GameObject에 Transform, MeshRenderer, SpriteRenderer, Animator, Collider 등의 컴포넌트를 연결합니다.
- Transform은 로컬 스케일·회전·이동 행렬을 만들고 부모의 월드 행렬과 결합합니다. 행렬이 갱신되면 자식 Transform도 갱신합니다.
- Camera 컴포넌트가 View 및 Perspective/Orthographic Projection 행렬을 계산합니다. RenderManager는 이 카메라 데이터와 오브젝트 Transform을 셰이더 상수 버퍼로 전달합니다.
- Scene은 레이어별 게임 객체를 보관하며, 추가·삭제를 예약해 업데이트 순회 도중 목록을 직접 변경하지 않도록 합니다.

![현재 Transform 계층 및 행렬 계산](./p1/이미지%20작업파일/ReadMe_Image/HoloCureClone_DX11_Transform.svg)

### RenderManager, UI 및 충돌 디버그 렌더링

RenderManager는 활성 렌더 객체를 모아 게임 오브젝트와 UI를 나눠 그립니다. UI 렌더링에는 카메라 View 행렬 대신 별도 UI 투영 행렬을 전달합니다. 
디버그 표시가 활성화된 Collider를 수집해 선 형태 메시로 그리는 경로도 있습니다.

![현재 RenderManager 렌더 흐름](./p1/이미지%20작업파일/ReadMe_Image/HoloCureClone_DX11_RenderFlow.svg)

### 현재 충돌 판정 범위

기존 AABB 도표는 기존 버전의 기록으로 남기고, 아래 그림은 현재 CollisionManager와 Collider 코드의 판정 범위를 나타냅니다.

![현재 충돌 판정 및 디버그 렌더 범위](./p1/이미지%20작업파일/ReadMe_Image/HoloCureClone_DX11_Collision.svg)

### Object Pool과 생명주기

객체 풀은 종류별 생성 함수를 등록하고 키별 비활성 객체를 보관합니다. Scene 업데이트에서 비활성 게임 객체를 씬 목록에서 제거한 뒤 풀에 반환하고, 다시 요청될 때 객체를 재사용합니다.

### 텍스트와 UI 레이아웃 데이터

- `SpriteTextRenderer`는 등록된 숫자, 영문 대·소문자, 일부 기호를 문자별 Sprite 렌더 데이터로 변환합니다. 지원하지 않는 문자는 기본 숫자 Sprite로 대체됩니다.
- 장비 설명은 GDI `DrawText`로 HBITMAP을 생성한 뒤 DirectX 텍스처로 만들어 표시하는 경로가 있습니다.
- `ResourceManager`는 실행 파일 폴더를 기준으로 `Resource`와 `Data` 경로를 구성합니다. UI 배치 JSON은 `Data/Ui`에서 읽고 HLSL 파일은 `Data/Shader/HLSL`에 둡니다.


### 셰이더 빌드와 CSO 상태

Visual Studio 프로젝트에는 `Data/Shader/HLSL`의 셰이더 파일을 `FxCompile` 대상으로 지정하고, `Data/Shader/CSO`에 컴파일 결과를 출력하는 설정이 있습니다.

다만 현재 런타임의 `ResourceManager`는 CSO 파일을 읽지 않고 `D3DCompileFromFile`을 통해 HLSL 파일을 직접 컴파일합니다. 따라서 CSO는 프로젝트의 빌드 설정 및 산출물로 관리되고 있으며, 현재 실행 경로에서는 사용하지 않습니다.

### 주요 문제 해결 사례

#### Transform 부모 스케일 적용 오류

- **문제:** 부모 Transform이 있는 상태에서 스케일을 변경했을 때 자식 Transform에 의도한 크기가 적용되지 않았습니다.
- **원인:** 부모의 월드 스케일을 기준으로 로컬 스케일을 계산했지만, 계산한 값을 실제 Transform에 적용하는 호출이 누락되어 있었습니다.
- **해결:** 계산된 로컬 스케일을 `SetLocalScale(scale)`로 적용하도록 수정했습니다.
- **결과:** 부모 Transform이 존재하는 경우에도 계산된 스케일이 반영되도록 수정했습니다.

#### 애니메이션 전환 중 Keyframe 인덱스 범위 초과

- **문제:** 애니메이션 전환 과정에서 새로운 애니메이션의 Keyframe 배열 범위를 벗어난 인덱스에 접근하는 오류가 발생했습니다. 당시 확인한 값은 인덱스 `4`, 배열 크기 `3`이었습니다.
- **원인:** 이전 애니메이션에서 사용하던 프레임 인덱스가 새로운 애니메이션으로 전환된 뒤에도 초기화되지 않고 사용되었습니다.
- **해결:** 인덱스가 새로운 애니메이션의 Keyframe 범위를 벗어나는 경우 첫 번째 Keyframe을 사용하도록 보완했습니다.
- **추가 수정:** 시작 및 종료 애니메이션의 Loop 설정을 조정해 종료 애니메이션이 반복되어 완료되지 않는 문제도 수정했습니다.

#### DamageText의 텍스트 렌더링 경로 문제

- **문제:** `SpriteTextRenderer`를 사용하는 DamageText가 의도한 방식으로 렌더링되지 않았습니다.
- **원인:** RenderManager에서 `SpriteRenderer`와 `SpriteTextRenderer`가 분기 처리되는 구조였고, 두 컴포넌트가 함께 존재하면 앞선 `SpriteRenderer` 분기에서 처리되어 텍스트 렌더링 경로에 도달하지 못했습니다.
- **해결:** DamageText에 불필요하게 추가되어 있던 `SpriteRenderer`를 제거해 `SpriteTextRenderer` 경로로 처리되도록 수정했습니다.
- **결과:** DamageText가 문자별 Sprite 렌더링 경로를 사용하도록 수정했습니다.

#### Object Pool 반환 객체의 렌더링 문제

- **문제:** Object Pool에 반환되어 비활성화된 객체가 렌더링 대상에 남아 있는 문제가 있었습니다.
- **원인:** 풀 반환에 따른 객체 비활성화와 RenderManager의 렌더링 대상 목록 관리가 분리되어 있었습니다.
- **해결:** 렌더링 대상을 수집할 때 기존 목록을 초기화하고, 활성 상태이며 `MeshRenderer`를 가진 객체만 수집하도록 수정했습니다.
- **결과:** 비활성 객체가 렌더링 대상에 남아 발생하던 문제를 개선했습니다.

#### Collider 디버그 렌더링 문제

- **문제:** Collider 디버그 렌더링 과정에서 상수 버퍼를 갱신하는 `Map()` 호출 중 오류가 발생했습니다.
- **원인:** 디버그 색상 정보를 전달하는 `_debugColorBuffer`의 생성 과정이 누락되어 있었습니다.
- **해결:** 디버그 색상 상수 버퍼를 생성하도록 수정했습니다.
- **추가 수정:** Collider 디버그 메시지가 UI보다 먼저 렌더링되면서 발생하던 깜빡임을 렌더링 순서를 조정해 해결했습니다.

#### Scene 종료 시 Collider 제거 과정의 크래시

- **문제:** 게임 종료 또는 Scene 정리 과정에서 Collider를 제거할 때 크래시가 발생했습니다.
- **원인:** GameObject와 Collider가 정리되는 시점, CollisionManager가 Collider를 관리하는 시점 사이에 정리 순서 문제가 있었습니다.
- **해결:** Scene 정리 과정에서 CollisionManager에 등록된 Collider를 먼저 제거한 뒤 GameObject를 정리하도록 순서를 조정했습니다.
- **확인 범위:** Scene 종료 시 발생하던 제거 순서 문제를 수정했습니다. Object Pool 반환 및 CollisionManager 전체 정리 과정의 수명 관리는 별도 검증이 필요합니다.

#### 실행 파일 직접 실행 시 리소스 및 UI 데이터 경로 문제

- **문제:** Visual Studio에서 실행할 때와 실행 파일을 직접 실행할 때 리소스 및 UI 레이아웃 JSON 파일을 찾는 동작이 달라지는 문제가 있었습니다. UI가 기본 위치에 표시되는 현상도 확인했습니다.
- **원인:** 상대 경로가 현재 작업 디렉터리를 기준으로 해석되어 실행 환경에 따라 기준 경로가 달라졌습니다.
- **해결:** `GetModuleFileNameW()`로 실행 파일 경로를 얻고, `std::filesystem::path`를 이용해 실행 파일이 위치한 디렉터리를 기준으로 `Resource`와 `Data` 경로를 구성하도록 수정했습니다. UI 레이아웃 JSON은 `Data/Ui`에서 관리하도록 정리했습니다.
- **결과:** Visual Studio의 작업 디렉터리에 의존하지 않고 실행 파일 위치를 기준으로 리소스와 데이터 파일을 탐색하도록 개선했습니다.

#### HLSL 파일 이동 후 Visual Studio 빌드 오류

- **문제:** HLSL 파일을 `Data/Shader/HLSL`로 이동한 뒤 `MSB6006: fxc.exe exited with code 1` 빌드 오류가 발생했습니다.
- **원인:** 실제 파일 위치는 변경되었지만 Visual Studio 프로젝트 파일에는 이전 HLSL 파일 경로가 남아 있었습니다.
- **해결:** 기존 프로젝트 항목을 제거하고 이동한 위치의 HLSL 파일을 다시 프로젝트에 등록했습니다.
- **결과:** 프로젝트의 셰이더 파일 경로 참조를 수정해 빌드 오류를 해결했습니다.

#### UI 레이아웃 JSON의 문자열 키 처리 문제

- **문제:** UI 레이아웃 JSON을 저장하고 불러오는 과정에서 `wstring` 키가 올바르게 직렬화되거나 조회되지 않는 문제가 있었습니다.
- **해결:** `wstring` 키를 `string`으로 변환해 JSON에 저장하고, 읽어온 문자열을 다시 `wstring`으로 변환하는 방식을 적용했습니다.
- **결과:** 당시 UI 레이아웃 저장 및 불러오기가 정상적으로 동작하는 것을 확인했습니다.

## 기존 WinAPI/GDI 버전의 설계 기록

이하 Scene, 장비, FSM, Collider, Camera, Object Pool, Signal, EditScene 설명은 기존 README에 정리된 WinAPI/GDI 프로젝트의 설계 과정입니다. DirectX 11 이전 버전의 구현 설명과 구분해 읽어 주세요.

### Scene System

ObjectManager 중심의 객체 관리 구조를 Scene 중심 구조로 변경하였다.

Scene이 객체의 생성 / 삭제 / 생명주기를 관리하며
씬 전환 시 불필요한 객체 순회를 방지하였다.

#### 개선 전

![ObjectManager](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-ObjectManager%20To%20Scene_1.drawio.png)

#### 개선 후

![ObjectManager](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-ObjectManager%20To%20Scene_2.drawio.png)


### Equipment System

#### 초기 설계

초기에는 Unity Component 구조를 참고하여 조합하는 구조를 고려하였다.

![초기 설계 구조도 이미지](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Equipment_1.drawio.png)

장비 데이터를 독립 컴포넌트로 분리하고, 필요한 기능을 조합하여 
재사용 가능한 구조를 목표로 하였다.

#### 문제

장비별로 다음과 같은 차이가 존재하였다.

- 공격 판정( 투사체 / 범위 공격)
- 특수 효과
- 레벨 효과
- 넉백 및 추가 공격 효과

프로젝트 진행 과정에서 장비별 요구 기능 차이가 증가하였다.

공통 컴포넌트만으로 처리할 경우
컴포넌트 수와 조합 복잡도가 증가하였고,
현재 프로젝트 규모에서는 관리 비용이 더 커질 것으로 판단하였다.

#### 변경 후

장비별 기능 차이를 고려하여 상속 기반 구조로 변경하였다.

![구조도 이미지(장비 현재)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Equipment_2.drawio.png)

각 장비는 고유한 능력치와 동작을 직접 구현하도록 설계하였다.
그 결과 장비 종류별 전용 클래스가 존재하는 구조가 되었다.

#### 고찰점

초기에는 범용성과 재사용성을 우선하여 컴포넌트 기반 구조를 생각하였지만,
현재 프로젝트 규모와 구조에서는 장비별 차이가 커 상속 기반 구조가 더 적합하다고 판단하였다.
향후에는 데이터 기반 설계와 기능 모듈화를 적용하여 재사용 가능 구조를 검토할 예정이다.

#### 향후 개선 방향

현재는 장비별 개별 구현 방식을 사용하였다.

향후에는 공격 방식, 상태 이상, 특수 효과를 독립 기능으로 분리하여 :

- 회전 공격
- 방향 지정 공격
- 지속 피해
- 추가 공격 (연속 공격)

등을 조합 가능한 구조로 개선하는 것을 검토하고 있다.



### 장비 선택 UI

#### 의도

플레이어 레벨업 시 무작위 장비 후보를 생성하고,
이를 UI에 표시하여 플레이어가 장비를 선택할 수 있도록 설계하였다.

![장비선택](./p1/이미지%20작업파일/ReadMe_Image/SelectEquipment.gif)

UI는 기능 단위별 Panel로 구성하였다.

![구조도 이미지(UI Panel)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-UI%20Panel_1.drawio.png)

![구조도 이미지(UI Panel)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-UI%20Panel_2.drawio.png)


#### 동작 방식

1. 플레이어 레벨업 발생
2. EquipmentManager에서 장비 후보 벡터를 생성
3. UI Panel에 데이터를 전달
4. 선택 시 해당 장비 장착 또는 해당 장비를 가지고 있는 경우 업그레이드를 진행

이미 보유한 장비일 경우 다음 레벨 효과를 표시하도록 구성하였다.

#### 특징

장비를 랜덤으로 리스트를 만들어서 UI에 정보를 넘겨주고 선택된 장비가
착용 또는 업그레이드가 진행이 되도록 하였다.

### FSM

![구조도 이미지(UI Panel)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-FSM_1.drawio.png)

#### 문제

상태 전환 시 애니메이션 변경 코드가 여러 곳에 흩어져 있었고
상태 변경 시 애니메이션 갱신이 누락되는 경우가 발생하였다.

#### 해결

상태를 변경해 주는 함수를 도입하였다.
```
SetState(State state);
```

상태 전환은 해당 함수로만 이루어지게 하였고
상태 변경 시 상태가 갱신이 되고 애니메이션 교체를 수행하도록 하였다.

SetState 호출시

![구조도 이미지(UI Panel)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-FSM_2.drawio.png)

1. 현재 상태와 새로운 상태가 같은지 판별
2. 상태가 다를 경우 상태 변경
3. 애니메이션 변경

을 수행하도록 하였다.


#### 결과

- 애니메이션 전환 누락 방지
- 호출 코드 단순화
- 디버깅 용이성 향상

### Collider

#### 의도
게임 로직과 충돌 처리를 분리하기 위해 Collider 시스템 제작

![구조도 이미지(SceneUpdate)](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Scene%20개선_2.drawio.png)

#### 구현

![AABB](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-AABB.drawio.png)

충돌 판정에는 AABB(Axis-Aligned Bounding Box)를 사용하였다.

각 객체의 중심 좌표와 크기를 기반으로
축 정렬 사각형 간 겹침 여부를 계산하여 충돌 판정하였다.

#### 고찰
프로젝트 규모상 Unity 같은 상용엔진 수준으로 세분화의 필요성을 느끼지 않아
게임 로직 / 충돌 처리 정도로 단순 분리하였다.


### Camera

#### 의도

맵 크기가 화면보다 크기에 플레이어 이동 시 카메라 추적 기능이 필요하였다.
카메라 위치 기준으로 월드 좌표를 화면 좌표로 변환하여 렌더링하였다.

#### 구현

초기에는 Component 구조를 고려하였다.
그러나 카메라를 독립적인 객체로 관리하는 것이
역할과 책임을 명확히 분리하는 데 더 적합하다고 판단하였다.

카메라가 GameObject를 상속 받은 형태로 변경하였다.

#### 기능

- Target 추적
- 자유 이동
- World -> Screen 변환 혹은 Screen -> World

```
Vec2 SceneManager::WorldToScreen(Vec2 pos)
{
	return pos - _cameraPos + Vec2(GWinSizeX / 2, GWinSizeY / 2);
}

Vec2 SceneManager::ScreenToWorld(Vec2 pos)
{
	return pos + _cameraPos - Vec2(GWinSizeX / 2, GWinSizeY / 2);
}
```

#### 구조
SceneManager가 현재 Scene의 Camera 위치를 관리한다.
렌더 시

![Camera](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Camera.drawio.png)

변환을 수행한다.

### Object Pool

#### 의도

투사체나 몬스터 등 반복적으로 많이 사용되는 객체가 많아
이걸 일일이 생성 및 삭제가 이루어지는 비용이 들어
동적 할당 및 해제 비용을 줄이기 위해
생성된 객체를 재사용하는 Object Pool 구조를 적용하였다.
미리 만들어 놓은 스톡이 부족한 경우 추가 생성하도록 구성을 하였다.

#### 문제

비활성 객체를 씬 내에서 들고 필요할 때마다 뒤에서부터 활성화 하였다.
부족하면 새로이 만들고 하여 삭제 비용을 최소화하려고 하였으나
비활성 객체가 씬에 계속 누적이 되며 순회하는 비용이 증가 하였다.

#### 해결

Object Pool을 만들어서 비활성화된 객체를 씬에서 제거하고
풀로 옮겨주고 씬의 순회 비용을 감소 시켜주었고

![Pool](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Pool.drawio.png)

반대로 풀에 있던 객체를 꺼내서 씬에 다시 넣어줌으로써 객체를 새로 만드는 것이 아닌
기존에 있던 객체를 Reset 함수를 호출하여 초기화를 시켜주고 재사용하였다.

#### 결과

- 몬스터 재사용 가능
- 투사체 재사용 가능
- 동적 할당 감소

#### 특징

- 비활성 객체 재사용
- 기본 UI는 예외처리(BaseUI or 게임 종료 같은 상황이나 씬전환 같은 상황시 비활성화 되는 애들은 제외)
- Scene 반환 구조

### Signal

#### 의도

기존에는 클래스간 서로 들고 있어서 의존성이 높은 상태였는데
의존성 해결을 위해 객체 간 직접 참조를 줄이고 의존성을 완화하기 위해 Signal(Event) 시스템을 도입하였다.
이벤트를 발행하면 구독 중인 객체가 이를 수신하는 구조로 설계를 변경 하는 것이 의존성 해결에 좋다고 생각하였다.

![Signal](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Signal.drawio.png)

##### 사용 사례
- HP 갱신
- EXP 갱신
- 레벨업 UI
- Game Over
- 장비 선택 UI

#### 특징

- Observer Pattern 기반
- Connection 구독 관리
- 자동 Disconnect
- 객체 결합도 감소

### EditScene

#### 원인

UI 배치 수정 시 좌표 수정 후 실행 후 확인
반복 작업이 발생,
이를 해결하고자 도입하였다.

#### 해결

EditScene을 만들어 Scene 내에서 UI를 선택하여 이동이 가능하게 하고

![uiSelect](./p1/이미지%20작업파일/ReadMe_Image/uiSelect.gif)

해당 UI의 좌표와 키 값을 저장하여 UI 초기화를 할 때 저장된 키 값을 기반으로 UI 정보를 로드하도록 구현하였다.

![uiLoad](./p1/이미지%20작업파일/ReadMe_Image/uiLoad.gif)

#### 결과

- UI 배치 작업 효율 증가
- 런타임 중 위치 수정 가능
- UI 레이아웃 데이터 저장 가능

#### 기능

- 위치 조정
- 저장, 불러오기

## 트러블 슈팅

### Scene

#### 문제

업데이트 중 객체 추가 / 삭제가 발생하면 문제가 발생하였다.

![이전 로직 구조도](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Scene%20개선_1.drawio.png)


객체 제거 이후 이미 제거된 객체 접근이나 잘못된 포인터로 접근하여 크래시가 발생하였다.

#### 해결

예약 시스템 도입

![현재 SceneUpdate 로직 구조도](./p1/이미지%20작업파일/ReadMe_Image/HoloCureCloneMain1-Scene%20개선_2.drawio.png)

즉시 추가 / 삭제를 수행하지 않고 로직 수행 후로 미루는 방식으로 처리하였다.

#### 결과

- Iterator 무효화 방지
- 생명 주기 안정화
- Update 중 안전한 생성 / 삭제 가능
- Scene 전환 시 객체 정리 단순화
- 객체 생명주기 관리 분리

### Signal

#### 문제

Signal 구독 시스템 구현 중 이벤트가 즉시 해제되는 문제가 발생

```
_expConn = std::move( player->OnExpChanged += ...	);

```

구독 직후 이벤트가 비정상적으로 끊어짐

#### 원인 분석

초기 구현은 Connection 이동 생성자가 실제 상태 이전을 수행하지 않았다.
```
Connection(Connection&&) noexcept
	{
		cout << "[DEBUG] Connection 이동 생성" << endl;
	}
```
이동 생성자 호출 여부를 확인하기 위해 디버그 로그만 남겨두고 실제 이전 로직을 구현하지 않았다.
operator += 결과로 생성된 임시 Connection 객체가 이동 후 소멸되며
결과적으로 
```
~Connection() { Disconnect(); }
```
호출하게 되어 구독이 제거가 되었다.

#### 해결

- Move semantics 수정
- Connection 생명주기 재설계
- shared_ptr<Node>, weak_ptr<Node> 도입
- Signal 파괴 시 dangling pointer 방지

#### 배운 점

처음에는 smart pointer 도입으로 문제가 해결 되었다고 판단했으나,
이후 분석 과정에서 실제 원인이 Move semantics와 객체 생명주기 관리였음을 확인하였다.
이 경험을 통해 포인터 종류보다 소유권과 객체 생명주기 설계의 중요함을 학습하였다.

### 월드 좌표 / 스크린 좌표 문제

#### 문제

DamageText가 카메라 이동 시 비정상적인 위치에 출력되는 문제가 발생하였다.

#### 원인

월드 좌표와 화면 좌표를 혼합하여 사용하고 있었다.
카메라 이동 시 월드 좌표와 화면 좌표 간 오차가 누적되었다.

#### 해결

렌더링 시 카메라 기준 좌표 변환을 적용하였다.


#### 고찰점

GDI의 TextOut이 무거워서 프레임 방어가 어렵다.
그래서 숫자 비트맵을 통해서 데미지를 출력하는 방식으로 변경하였다.

### 레벨업 중 비정상적 공격 발생

#### 문제

게임 정지 상태(LevelUp UI)에서도 공격 객체가 생성되는 문제가 발생하였다.

#### 증상

- 게임이 UI를 제외한 게임 로직은 정지 상태여야 하지만 장비는 계속 동작하였다.
- 장비 선택을 하지 않고 일정 시간 대기 후 선택하면, 그동안 생성된 투사체들이 한 번에 활성화되며
다수의 피해가 발생하였다.
- 일부 상황에서는 정상적인 쿨타임 규칙을 벗어나 동일한 공격 객체가 여러 개 존재하는 현상이 발생하였다.

#### 원인

EquipmentManager Update에서 게임 상태를 확인하지 않고 장비 업데이트를 수행하고 있었다.

그 결과 레벨업 UI로 게임이 정지된 상태에서도 장비 쿨타임이 계속 진행되었고, 공격 객체가 생성되고 있었다.

#### 해결

```
if (GET_SINGLE(GameManager)->GetState() != GameState::Playing)
	return;

```

게임 상태가 Playing 일 때만 장비 업데이트가 수행되도록 수정하였다.

#### 결과

- 레벨업 중 공격 객체 생성 방지
- 의도하지 않은 투사체 누적 제거
- 게임 정지 상태와 실제 시스템 동작 일치

#### 배운 점

게임 상태(State)를 도입하는 것만으로는 충분하지 않으며,

각 시스템이 현재 상태에서 동작해야 하는지, 정지해야 하는지 명확히 정의하는 것의
중요함을 배웠다.

또한 객체 자체의 버그보다 상위 게임 상태 관리가 예상치 못한 문제의 원인이 될 수 있다는
점을 경험하였다.

## 개발 환경 및 실행 방법

- Visual Studio 솔루션: `p1.sln`
- C++ 표준: C++20
- 프로젝트 설정: Windows SDK 10.0, 플랫폼 도구 집합 v145
- 외부 의존성: Windows SDK의 WinAPI/Direct3D 11 개발 구성 요소, 저장소의 DirectXTex 헤더 및 정적 라이브러리, DirectXMath 헤더

Visual Studio에서 `p1.sln`을 열고 `Debug|x64` 또는 `Release|x64` 구성을 빌드합니다. 현재 프로젝트 파일은 x64 Debug와 Release 빌드 후 `Resource`와 `Data`를 실행 파일 출력 폴더로 복사합니다.

```text
실행 출력 폴더/
├─ p1.exe
├─ Resource/
│  └─ Sprite/ ...
└─ Data/
   ├─ Ui/                 # UI 레이아웃 JSON
   └─ Shader/
      ├─ HLSL/            # 런타임에서 읽는 HLSL
      └─ CSO/             # FxCompile 출력 파일
```

실행 파일은 구성에 따라 저장소의 `Debug` 또는 `Release` 폴더에 생성됩니다. 실행 시 실행 파일이 있는 폴더를 기준으로 `Resource`와 `Data`를 찾도록 코드가 작성되어 있습니다.

프로젝트 파일의 추가 include 경로에는 현재 개발 환경의 절대 경로가 포함되어 있습니다. 저장소를 다른 위치에 체크아웃하는 경우 해당 경로를 조정해야 할 수 있습니다. Win32 구성은 x64와 같은 Resource/Data 복사 후처리 명령이 확인되지 않아 이 실행 안내에서는 제외했습니다.


## Retrospective

프로젝트를 진행하며 Scene 기반 객체 관리,
Object Pool, Signal(Event) 시스템 등을 직접 구현하면서
객체 생명주기와 의존성 관리의 중요성을 학습할 수 있었다.

특히 Signal 시스템 구현 과정에서 발생한 Move Semantics 문제를 분석하며
스마트 포인터 자체보다 객체의 소유권과 생명주기 설계가 더 중요하다는 점을 경험하였다.

향후에는 Engine / Content Layer를 더욱 명확히 분리하고
데이터 기반 장비 시스템을 도입하여 확장성을 개선할 예정이다.

프로젝트 초반에는 기능 구현에 집중하였으나,
개발이 진행될수록 객체 생명주기 관리와 시스템 간 의존성 관리가
프로젝트 안전성에 큰 영향을 준다는 점을 경험하였다.

특히, Scene, Object Pool, Signal 시스템을 직접 구현하고
관련 문제를 디버깅하는 과정에서
단순 기능 구현보다 설계와 책임 분리가 중요하다는 점을 학습할 수 있었다.

