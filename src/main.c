// ARK-360: primeiro bootstrap de vídeo e controle para Xbox 360 RGH/JTAG.
// Esta versão valida a inicialização do título; ainda não é o protótipo 3D.

#include <stdbool.h>
#include <stdint.h>

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"

enum {
    SPLASH_MS = 1500,
    BUFFERS = 2,
    SWAP_INTERVAL = 1,
    BEGIN_TIMEOUT_MS = 5000,
    CLEAR_ARGB = 0xFF17351F,
};

static void run(uint32_t width, uint32_t height)
{

    for (;;) {
        INPUT_STATE input = { 0 };
        if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
            (input.gamepad.buttons & INPUT_GAMEPAD_BACK)) {
            xsdk_log_write("ARK-360: botão Back pressionado; encerrando");
            return;
        }

        uint32_t address = 0;
        const NTSTATUS status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);
        if (!NT_SUCCESS(status)) {
            xsdk_log_write("ARK-360: xsdk_present_begin falhou: 0x%08X",
                           (unsigned)status);
            return;
        }

        // Nesta etapa, apenas limpamos o quadro. O renderizador 3D será
        // adicionado depois que o bootstrap estiver validado no hardware.
        xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
        xsdk_present_end();
    }
}

int main(void)
{
    xsdk_log_write("ARK-360: inicializando bootstrap");
    xsdk_log_write("ARK-360: pressione Back para sair");

    const NTSTATUS splash = xsdk_splash_show(SPLASH_MS);
    if (!NT_SUCCESS(splash)) {
        xsdk_log_write("ARK-360: splash indisponível: 0x%08X",
                       (unsigned)splash);
    }

    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("ARK-360: xsdk_gpu_open falhou: 0x%08X",
                       (unsigned)status);
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, BUFFERS, SWAP_INTERVAL,
                               &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("ARK-360: xsdk_present_open falhou: 0x%08X",
                       (unsigned)status);
        (void)xsdk_gpu_close();
        return 1;
    }

    xsdk_log_write("ARK-360: vídeo iniciado em %ux%u",
                   (unsigned)width, (unsigned)height);

    run(width, height);

    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("ARK-360: xsdk_gpu_close falhou: 0x%08X",
                       (unsigned)status);
    }

    xsdk_log_write("ARK-360: encerrado");
    return 0;
}
