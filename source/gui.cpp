#include "imgui.h"
#include <stdio.h>
#include <float.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "server/http_server.h"
#include "windows.h"
#include "gui.h"
#include "SDL2/SDL.h"
#include "imgui_impl_sdl.h"
#include "imgui_impl_sdlrenderer.h"
#include "lang.h"
#include "fonts.h"

int gui_mode = GUI_MODE_BROWSER;


// Read-only monitor; startup and installation stay in the original backend.
static const char *LocalIP()
{
    static char ip[INET_ADDRSTRLEN] = "Indisponivel";
    static Uint32 last = 0;
    const Uint32 now = SDL_GetTicks();
    if (last && now - last < 3000) return ip;
    last = now;
    snprintf(ip, sizeof(ip), "Indisponivel");
    const int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return ip;
    sockaddr_in dst = {};
    dst.sin_family = AF_INET;
    dst.sin_port = htons(9);
    inet_pton(AF_INET, "192.0.2.1", &dst.sin_addr);
    if (connect(fd, (sockaddr *)&dst, sizeof(dst)) == 0)
    {
        sockaddr_in local = {};
        socklen_t len = sizeof(local);
        if (getsockname(fd, (sockaddr *)&local, &len) == 0 &&
            local.sin_addr.s_addr != 0)
            inet_ntop(AF_INET, &local.sin_addr, ip, sizeof(ip));
    }
    close(fd);
    return ip;
}

static void CenterText(ImDrawList *draw, float x, float y, float size, ImU32 color, const char *text)
{
    ImFont *font = ImGui::GetFont();
    const float width = font->CalcTextSizeA(size, FLT_MAX, 0.0f, text).x;
    draw->AddText(font, size, ImVec2(x - width * 0.5f, y), color, text);
}

static void InstallerMonitor()
{
    static const Uint32 started = SDL_GetTicks();
    static Uint32 last_probe = 0;
    static bool backend_ready = false;
    const Uint32 now = SDL_GetTicks();
    if (!last_probe || now - last_probe >= 2000)
    {
        last_probe = now;
        // Verify the actual ezRemote Server endpoint, not just a socket.
        httplib::Client client("http://127.0.0.1:6701");
        client.set_connection_timeout(0, 250000);
        client.set_read_timeout(0, 250000);
        auto response = client.Get("/version");
        backend_ready = response && response->status == 200 && !response->body.empty();
    }

    const bool http_ready = svr != nullptr && svr->is_running();
    const char *ip = LocalIP();
    const bool network_ready = strcmp(ip, "Indisponivel") != 0;
    const bool ready = http_ready && backend_ready && network_ready;
    const bool starting = !ready && now - started < 15000;
    const bool connected = ready && HttpServer::DecksConnected();
    const ImU32 status_color = ready ? IM_COL32(74,222,128,255) :
        starting ? IM_COL32(234,179,8,255) : IM_COL32(248,113,113,255);
    const char *status = ready ? "Servidor ativo" :
        starting ? "Iniciando servidor..." : "Falha na inicialização";
    const char *hint = ready ? (connected ? "Conectado ao Decks" : "Aguardando downloads do Decks") :
        starting ? "Inicialização automática" :
        !network_ready ? "Verifique a conexão de rede do PS4" :
        !http_ready ? "Servidor HTTP indisponível. Verifique a porta e reabra o aplicativo." :
        "Ative o BIN Loader do GoldHEN e reabra o aplicativo.";

    ImDrawList *draw = ImGui::GetBackgroundDrawList();
    const ImVec2 screen = ImGui::GetIO().DisplaySize;
    const float scale = screen.x / 1920.0f;
    const float cx = screen.x * 0.5f;
    const float cy = screen.y * 0.5f;
    const ImU32 white = IM_COL32(244,244,245,255);
    const ImU32 muted = IM_COL32(158,158,166,255);
    draw->AddRectFilled(ImVec2(0,0), screen, IM_COL32(9,9,11,255));
    CenterText(draw, cx, cy-205*scale, 64*scale, white, "PKG INSTALLER");
    const ImVec2 a(cx-620*scale, cy-70*scale);
    const ImVec2 b(cx+620*scale, cy+205*scale);
    draw->AddRectFilled(a,b,IM_COL32(21,21,24,255),20*scale);
    draw->AddRect(a,b,IM_COL32(48,48,53,255),20*scale);
    const float status_size = 48*scale;
    const float status_width = ImGui::GetFont()->CalcTextSizeA(status_size, FLT_MAX, 0.0f, status).x;
    draw->AddCircleFilled(ImVec2(cx-status_width*0.5f-28*scale,cy-5*scale),9*scale,status_color);
    CenterText(draw,cx,cy-30*scale,status_size,status_color,status);
    char address[96];
    snprintf(address,sizeof(address),"IP: %s  |  Porta: %d",ip,http_server_port);
    CenterText(draw,cx,cy+58*scale,36*scale,white,address);
    CenterText(draw,cx,cy+127*scale,30*scale,muted,hint);
    CenterText(draw,cx,screen.y-80*scale,25*scale,IM_COL32(115,115,125,255),"Powered by ezRemote Client");
}

namespace GUI
{
	int RenderLoop(SDL_Renderer *renderer)
	{
		Windows::Init();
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

				InstallerMonitor();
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
