#include "imgui.h"
#include <stdio.h>
#include "windows.h"
#include "gui.h"
#include "SDL2/SDL.h"
#include "imgui_impl_sdl.h"
#include "imgui_impl_sdlrenderer.h"
#include "lang.h"
#include "fonts.h"

int gui_mode = GUI_MODE_BROWSER;


static void InstallerTheme()
{
    ImGuiStyle &s = ImGui::GetStyle();
    s.WindowRounding = 12.0f;
    s.FrameRounding = 9.0f;
    s.PopupRounding = 12.0f;
    s.GrabRounding = 8.0f;
    s.ScrollbarRounding = 8.0f;
    s.Colors[ImGuiCol_WindowBg] = ImVec4(0.035f,0.035f,0.045f,1);
    s.Colors[ImGuiCol_PopupBg] = ImVec4(0.075f,0.075f,0.085f,1);
    s.Colors[ImGuiCol_FrameBg] = ImVec4(0.12f,0.12f,0.13f,1);
    s.Colors[ImGuiCol_Button] = ImVec4(0.23f,0.17f,0.055f,1);
    s.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.65f,0.43f,0.08f,1);
    s.Colors[ImGuiCol_ButtonActive] = ImVec4(0.83f,0.56f,0.10f,1);
    s.Colors[ImGuiCol_Header] = ImVec4(0.27f,0.20f,0.06f,1);
    s.Colors[ImGuiCol_HeaderHovered] = s.Colors[ImGuiCol_ButtonHovered];
    s.Colors[ImGuiCol_HeaderActive] = s.Colors[ImGuiCol_ButtonActive];
    s.Colors[ImGuiCol_CheckMark] = ImVec4(1,0.76f,0.15f,1);
    s.Colors[ImGuiCol_NavHighlight] = s.Colors[ImGuiCol_CheckMark];
    s.Colors[ImGuiCol_Border] = ImVec4(0.30f,0.24f,0.12f,1);
}

namespace GUI
{
	int RenderLoop(SDL_Renderer *renderer)
	{
		Windows::Init();
		InstallerTheme();
		while (!done)
		{
			if (gui_mode == GUI_MODE_BROWSER)
			{
				SDL_Event event;
				while (SDL_PollEvent(&event))
				{
					ImGui_ImplSDL2_ProcessEvent(&event);
				}
				GImGui->GcCompactAll = true;

				// Apply a pending language change before starting the frame:
				// the strings and, when the script differs, the font atlas are
				// rebuilt while no draw data references the old texture.
				if (Lang::ApplyPendingReload())
				{
					ImGui_ImplSDLRenderer_DestroyDeviceObjects();
					Fonts::Load();
					ImGui_ImplSDLRenderer_CreateDeviceObjects();
				}

				ImGui_ImplSDLRenderer_NewFrame();
				ImGui_ImplSDL2_NewFrame();

				ImGui::NewFrame();

				Windows::HandleWindowInput();
				Windows::MainWindow();
				Windows::ExecuteActions();

				ImGui::Render();
				ImGui_ImplSDLRenderer_RenderDrawData(ImGui::GetDrawData());
				SDL_RenderPresent(renderer);

			}
			else if (gui_mode == GUI_MODE_IME)
			{
				Windows::HandleImeInput();
			}
		}
		return 0;
	}
}
