#include "FreeRTOS.h"
#include "task.h"
#include "FreeRTOS_IP.h"
#include "mongoose.h"

static const uint8_t ucIPAddress[4]        = { 192, 168, 100, 10 };
static const uint8_t ucNetMask[4]          = { 255, 255, 255, 0 };
static const uint8_t ucGatewayAddress[4]   = { 192, 168, 100, 1 };
static const uint8_t ucDNSServerAddress[4] = { 8, 8, 8, 8 };
static const uint8_t ucMACAddress[6]       = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 };

static void http_ev_handler(struct mg_connection *c, int ev, void *ev_data) {
    (void)c; (void)ev; (void)ev_data;
}

static void mg_task(void *pvParameters) {
    (void)pvParameters;
    struct mg_mgr mgr;

    mg_mgr_init(&mgr);
    mg_http_listen(&mgr, "http://0.0.0.0:80", http_ev_handler, NULL);

    for (;;) {
        mg_mgr_poll(&mgr, 100);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void vApplicationIPNetworkEventHook_Multi(eIPCallbackEvent_t eNetworkEvent,
                                          struct xNetworkEndPoint *pxEndPoint) {
    (void)eNetworkEvent;
    (void)pxEndPoint;
}

BaseType_t xApplicationGetRandomNumber(uint32_t *pulNumber) {
    static uint32_t seed = 0x12345678;
    seed = seed * 1664525u + 1013904223u;
    *pulNumber = seed;
    return pdTRUE;
}

uint32_t ulApplicationGetNextSequenceNumber(uint32_t ulSourceAddress, uint16_t usSourcePort,
                                            uint32_t ulDestinationAddress, uint16_t usDestinationPort) {
    (void)ulSourceAddress; (void)usSourcePort;
    (void)ulDestinationAddress; (void)usDestinationPort;
    uint32_t r = 0;
    xApplicationGetRandomNumber(&r);
    return r;
}

bool mg_random(void *buf, size_t len) {
    uint8_t *p = (uint8_t *)buf;
    for (size_t i = 0; i < len; i++) p[i] = (uint8_t)(i ^ 0xA5);
    return true;
}

int main(void) {
    static NetworkInterface_t xInterfaces[1];
    static NetworkEndPoint_t xEndPoints[1];

    extern NetworkInterface_t *pxFillInterfaceDescriptor(BaseType_t xEMACIndex,
                                                         NetworkInterface_t *pxInterface);
    pxFillInterfaceDescriptor(0, &xInterfaces[0]);
    FreeRTOS_FillEndPoint(&xInterfaces[0], &xEndPoints[0],
                          ucIPAddress, ucNetMask, ucGatewayAddress,
                          ucDNSServerAddress, ucMACAddress);
    FreeRTOS_IPInit_Multi();

    xTaskCreate(mg_task, "mg", 2048, NULL, tskIDLE_PRIORITY + 2, NULL);

    vTaskStartScheduler();
    for (;;);
}

