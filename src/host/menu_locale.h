// Localize the iOS menu without replacing its lifecycle/input-specific page code.
#pragma once
#include "text.h"
#include <string>
#include <string_view>
#include <unordered_map>

namespace menu_locale {
inline std::string translate(const std::string &s)
{
	if (s.empty() || tr::current() == tr::lang::en) return s;
	if (tr::current() == tr::lang::ko) {
		static const std::unordered_map<std::string_view, const char *> local = {
			{"Smooth motion", "스무드 모션"}, {"Show FPS", "FPS 표시"}, {"Pad buttons", "버튼 설정"},
			{"Resume", "게임으로 돌아가기"}, {"Language", "언어"},
			{"Screen filter and colours", "화면 필터와 색상"},
			{"Set the picture shape, fight HUD and FPS display.", "화면 비율, 대전 HUD와 FPS 표시를 설정합니다."},
			{"Set native resolution and renderer quality.", "해상도와 렌더링 품질을 설정합니다."},
			{"Set screen filters, brightness, gamma and arcade colours.", "화면 필터, 밝기, 감마와 아케이드 색감을 설정합니다."}, {"Log file", "로그 파일"}, {"Save the app's diagnostic log from the next launch.", "다음 실행부터 앱의 진단 로그를 저장합니다."},
			{"Fly with the two sticks, LT/RT down/up and Y to reset. Change this setting or press Back + R3 to stop. Only the picture changes; this setting is off after restarting.", "양쪽 스틱과 LT/RT로 이동하고 Y로 카메라를 초기화합니다. 이 설정이나 Back + R3으로 종료합니다. 화면만 바뀌고, 재시작하면 꺼집니다."},
			{"Choose seed", "시드 선택"}, {"Choose Player 1 seed", "1P 시드 선택"}, {"Choose Player 2 seed", "2P 시드 선택"},
			{"Use this named seed for the selected fighter.", "선택한 플레이어에게 이 시드를 적용합니다."},
			{"Choose the first letter of the seed.", "시드의 첫 글자를 선택합니다."},
			{"Normal uses the original fighters; Random makes a fighter. For a named seed, open Choose seed below.", "기본은 원본 캐릭터를 사용하고 랜덤은 캐릭터를 생성합니다. 이름이 있는 시드는 아래에서 선택합니다."},
			{"A named seed makes the same fighter and move set on every device.", "같은 시드는 모든 기기에서 같은 캐릭터와 기술을 생성합니다."},
			{"Choose whether computer opponents use random fighters.", "컴퓨터 상대에게 랜덤 캐릭터를 적용합니다."},
			{"The menus' language. Auto follows the system's. The game's own text is unchanged.", "메뉴 언어를 선택합니다. 자동은 기기의 언어를 따릅니다. 게임 자체의 글자는 변경되지 않습니다."},
			{"Present at a display refresh when supported.", "지원되는 경우 화면 주사율에 맞춰 표시합니다."},
			{"Interpolation limit", "보간 프레임 제한"}, {"Limit extra Smooth Motion pictures, leaving original game frames intact.", "원본 게임 프레임은 유지하고 스무드 모션이 만드는 추가 프레임만 제한합니다."},
			{"The most pictures shown a second. Screen's: one for each refresh of your screen. Off: no limit. Only the pictures change: the game always runs at the arcade's own speed.", "초당 표시 프레임 수를 제한합니다. 화면 기준은 주사율을 따르고, 꺼짐은 제한하지 않습니다. 원본 게임 속도는 바뀌지 않습니다."},
			{"Screen", "화면 기준"}, {"Fight HUD", "대전 HUD"}, {"Show or hide health bars, names and the timer during fights.", "대전 중 체력, 이름과 타이머를 표시하거나 숨깁니다."},
			{"Resolution", "해상도"}, {"Original 1x-6x render scales, followed by direct 2868 x 1320 rendering. All resolutions honor Picture shape.", "원본 해상도의 1~6배 또는 2868 × 1320 직접 렌더링을 선택합니다. 모든 해상도에 화면 비율 설정이 적용됩니다."},
			{"2868 x 1320 (iPhone)", "2868 × 1320 (iPhone)"},
			{"Smooth softens the stage backgrounds so they don't look blocky when enlarged. Off keeps their original pixels. Applies to stage backgrounds, including native resolution; fighters and HUD stay sharp.", "스테이지 배경을 확대할 때 부드럽게 표시합니다. 끄면 원본 픽셀을 유지합니다. 기본 해상도에도 적용되며 캐릭터와 HUD에는 영향을 주지 않습니다."},
			{"100% is the original picture. Increase up to 200% to brighten the game; bright highlights may clip. Menus and touch controls are unchanged.", "100%는 원본 밝기입니다. 최대 200%까지 높일 수 있지만 밝은 부분은 하얗게 보일 수 있습니다. 메뉴와 터치 조작에는 영향을 주지 않습니다."},
			{"Use the colours of an arcade monitor or TV. Off keeps the original colours.", "아케이드 모니터나 TV의 색감을 적용합니다. 끄면 원본 색상을 유지합니다."},
			{"Higher gamma lifts midtones without changing black or white. 100% is the original.", "감마를 높이면 흑백 기준은 그대로 두고 중간 밝기가 올라갑니다. 100%는 원본입니다."},
			{"Shows the frame rate inside the screen's safe area.", "화면의 안전 영역 안에 프레임레이트를 표시합니다."},
			{"Show the original cabinet's CPU, polygon and hit information. Changing it restarts the game.", "원본 아케이드의 CPU, 폴리곤 및 타격 정보를 표시합니다. 변경하면 게임이 재시작됩니다."},
			{"Choose the first local versus stage. Solo play keeps its own stage order.", "로컬 대전의 첫 스테이지를 고릅니다. 싱글 플레이의 순서는 그대로입니다."},
			{"Dural", "듀랄"}, {"Keep the selected fighters at full energy.", "선택한 캐릭터의 체력을 최대치로 유지합니다."},
			{"Fighters without infinite energy start with one point of health.", "무한 체력이 아닌 캐릭터는 체력 1로 시작합니다."},
			{"Hold the round timer while the fight is active.", "대전 중 라운드 타이머를 멈춥니다."},
			{"Change the ring-out boundary without changing the stage.", "스테이지는 그대로 두고 링 아웃의 경계를 바꿉니다."},
			{"On Jacky's stage: arcade code, one player holding it, or automatic.", "재키 스테이지의 새를 원본 방식, 한 사람의 버튼 입력 또는 자동으로 등장시킵니다."},
			{"Cheats: a change restarts the game when the menu closes", "치트: 변경 후 메뉴를 닫으면 게임이 재시작됩니다"},
			{"Set energy, knockouts, time, ring size and Jacky's bird.", "체력, KO, 시간, 링 크기와 재키 스테이지의 새를 설정합니다."},
			{"Puts a fighter the arcade never let you pick in Akira's spot on the player select, for either player: Dural, the final boss, or MUE and KOJAC, two unused fighters left in the game (Lion's body with Akira's moves, from its debug menu). The select shows their portrait with Akira's name and profile.", "캐릭터 선택에서 아키라 대신 최종 보스 듀랄 또는 미사용 캐릭터 MUE와 KOJAC를 선택할 수 있습니다. 캐릭터 얼굴은 바뀌지만 이름과 프로필은 아키라로 표시됩니다."},
			{"Assign a second key for each action.", "각 동작에 두 번째 키를 지정합니다."},
			{"Assign a second button for each action.", "각 동작에 두 번째 버튼을 지정합니다."},
			{"Put this player's keys and buttons back as they were.", "이 플레이어의 키와 버튼을 기본값으로 되돌립니다."},
			{"Vibration", "진동"}, {"Impacts follow damage, with a longer finish on knockout.", "피해량에 맞춰 진동하고 KO 때는 더 길게 울립니다."},
			{"Vibration strength", "진동 강도"}, {"Overall intensity; does not change gameplay.", "전체 진동 강도를 조절합니다. 게임 동작은 바뀌지 않습니다."},
			{"Vibration players", "진동 대상"}, {"Choose who receives feedback. With Both, phone fallback follows player 1; controllers follow their assigned player.", "진동을 받을 플레이어를 고릅니다. 양쪽을 선택하면 휴대전화는 1P 기준으로, 각 패드는 배정된 플레이어 기준으로 진동합니다."},
			{"Sharpness, antialiasing, screen shape, background and screen filters, frame rate and fullscreen.", "선명도, 계단 현상 완화, 화면 비율, 배경과 화면 필터, 프레임레이트를 설정합니다."},
			{"Play style and reset.", "언어와 플레이 방식, 게임 재시작을 설정합니다."},
			{"Difficulty, ring size, rounds, continues and the service menu. Changing them restarts the game.", "난이도, 링 크기, 라운드, 이어하기와 서비스 메뉴를 설정합니다. 변경하면 게임이 재시작됩니다."},
			{"Play as Dural, or as MUE or KOJAC, unused fighters left in the game. Changing it restarts the game.", "듀랄이나 미사용 캐릭터 MUE와 KOJAC로 플레이합니다. 변경하면 게임이 재시작됩니다."},
			{"Sega arcade (ARI, 9300 K)", "세가 아케이드 (ARI, 9300 K)"}, {"BT.601 NTSC (9300 K, Japan)", "BT.601 NTSC (9300 K, 일본)"},
			{"BT.601 NTSC (6500 K, US)", "BT.601 NTSC (6500 K, 미국)"}, {"BT.601 PAL (6500 K, Europe, Australia)", "BT.601 PAL (6500 K, 유럽·호주)"},
		};
		if (auto it = local.find(s); it != local.end()) return it->second;
		constexpr std::string_view unavailable = " (unavailable)";
		if (s.ends_with(unavailable)) return translate(s.substr(0, s.size() - unavailable.size())) + " (사용 불가)";
	}
	static const auto by_english = [] {
		std::unordered_map<std::string_view, tr::text> index;
		for (size_t i = 0; i < tr::data::COUNT; ++i)
			index.emplace(tr::data::EN[i], tr::text{static_cast<uint16_t>(i)});
		return index;
	}();
	if (const auto it = by_english.find(s); it != by_english.end()) return tr::get(it->second);
	return s;
}
} // namespace menu_locale
