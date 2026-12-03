/* http_selftest.c — 本地验证 DLL 新增的 HTTP 分支（不进 CE 也能跑）
 * 编译：cl /nologo /O2 http_selftest.c ws2_32.lib kernel32.lib user32.lib /Fe:http_selftest.exe
 * 用法：http_selftest.exe [port]   默认 18171，监听 30 秒
 */
#include "ce_mcp_tcp.c"

int main(int argc, char **argv) {
    int port = (argc > 1) ? atoi(argv[1]) : 18171;

    dbg_init();
    if (!start_tcp_server(port, "127.0.0.1")) {
        printf("start_tcp_server failed\n");
        return 1;
    }
    printf("listening on 127.0.0.1:%d (HTTP + legacy frames)\n", g_bridge.listen_port);
    fflush(stdout);
    Sleep(30000);

    g_bridge.running = 0;
    Sleep(1500);
    printf("done\n");
    return 0;
}
