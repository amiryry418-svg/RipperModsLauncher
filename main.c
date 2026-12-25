#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#include <orbis/UserService.h>
#include <orbis/Net.h>
#include <orbis/SystemService.h>
#include <orbis/AppInstUtil.h>
#include <orbis/AppMgr.h>

#define API_HOST "rippermods.ir"
#define API_PATH "/verify"
#define API_PORT 443
#define GAME_TITLE_ID "CUSA00419"
#define CODE_LEN 8

// تابع ساده برای خواندن MAC از /sys/class/net/eth0/address
int get_mac_address(char *mac_out) {
    FILE *fp = fopen("/sys/class/net/eth0/address", "r");
    if (!fp) {
        fp = fopen("/sys/class/net/wlan0/address", "r");
    }
    if (!fp) return -1;

    char buf[32] = {0};
    fgets(buf, sizeof(buf), fp);
    fclose(fp);

    // حذف دو نقطه‌ها و کاراکترهای اضافی
    int j = 0;
    for (int i = 0; buf[i] && j < 12; i++) {
        if (buf[i] != ':' && buf[i] != '\n' && buf[i] != '\r') {
            mac_out[j++] = buf[i];
        }
    }
    mac_out[j] = '\0';
    return (j == 12) ? 0 : -1;
}

// تابع ساده HTTP POST (بدون HTTPS) — برای تست اولیه
// در نسخه بعدی HTTPS اضافه می‌شود
int http_post(const char *host, int port, const char *path, const char *json_body, char *response, int resp_size) {
    struct hostent *server = gethostbyname(host);
    if (!server) return -1;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    memcpy(&addr.sin_addr.s_addr, server->h_addr, server->h_length);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }

    char request[1024];
    int body_len = strlen(json_body);
    snprintf(request, sizeof(request),
        "POST %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        path, host, body_len, json_body);

    send(sock, request, strlen(request), 0);

    int total = 0;
    while (total < resp_size - 1) {
        int n = recv(sock, response + total, resp_size - 1 - total, 0);
        if (n <= 0) break;
        total += n;
    }
    response[total] = '\0';
    close(sock);
    return total;
}

// نمایش پیام ساده در کنسول (در نسخه A فقط از printf استفاده می‌کنیم)
void show_message(const char *msg) {
    printf("%s\n", msg);
    fflush(stdout);
}

// خواندن کد ۸ کاراکتری از کاربر (در نسخه A: از ورودی استاندارد)
int read_code(char *code_out) {
    show_message("ENTER 8-CHAR CODE:");
    if (!fgets(code_out, CODE_LEN + 2, stdin)) return -1;
    // حذف newline
    code_out[strcspn(code_out, "\r\n")] = 0;
    return (strlen(code_out) == CODE_LEN) ? 0 : -1;
}

int main(int argc, char *argv[]) {
    // 1. خواندن MAC
    char mac[16] = {0};
    if (get_mac_address(mac) != 0) {
        show_message("ERROR: Cannot read MAC");
        sleep(3);
        return 1;
    }

    // 2. خواندن کد از کاربر
    char code[CODE_LEN + 2] = {0};
    if (read_code(code) != 0) {
        show_message("ERROR: Invalid code length");
        sleep(3);
        return 1;
    }

    // 3. ساخت JSON
    char json[256];
    snprintf(json, sizeof(json), "{\"code\":\"%s\",\"mac\":\"%s\"}", code, mac);

    // 4. ارسال به سرور
    char response[2048] = {0};
    int n = http_post(API_HOST, 80, API_PATH, json, response, sizeof(response));
    if (n <= 0) {
        show_message("ERROR: Network failed");
        sleep(3);
        return 1;
    }

    // 5. بررسی پاسخ (ساده: جستجوی "ok":true)
    if (strstr(response, "\"ok\":true") != NULL || strstr(response, "\"ok\": true") != NULL) {
        show_message("SUCCESS! Launching GTA V...");
        sleep(2);

        // 6. اجرای بازی
        // (در نسخه A ساده: استفاده از sceLncUtilLaunchApp)
        // این بخش در نسخه بعدی کامل می‌شود
        // int rc = sceLncUtilLaunchApp(GAME_TITLE_ID, NULL, 0);
        // if (rc < 0) show_message("ERROR: Launch failed");

        show_message("GAME LAUNCHED (placeholder)");
        sleep(5);
    } else {
        show_message("ERROR: Invalid code or wrong device");
        sleep(5);
        return 1;
    }

    return 0;
}
