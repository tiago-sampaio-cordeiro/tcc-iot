#include "contiki.h"
#include "coap-engine.h"
#include "net/packetbuf.h"
#include "net/ipv6/uipbuf.h"
#include "net/ipv6/uip.h"
#include "sys/log.h"
#include <stdio.h>
#include <string.h>

#define LOG_MODULE "CoAP-Server"
#define LOG_LEVEL LOG_LEVEL_INFO

static uint32_t pacotes_recebidos = 0;

static void
res_get_handler(coap_message_t *request, coap_message_t *response,
                uint8_t *buffer, uint16_t preferred_size, int32_t *offset)
{
  pacotes_recebidos++;

  int16_t rssi = (int16_t)packetbuf_attr(PACKETBUF_ATTR_RSSI);

  // Acessa diretamente o cabeçalho IP e lê o campo ttl
  uint8_t ttl = 0;
  if (UIP_IP_BUF != NULL)
  {
    ttl = UIP_IP_BUF->ttl;
  }
  uint8_t saltos = (ttl > 0) ? (64 - ttl) : 0;

  LOG_INFO("PKT_RECV seq=%" PRIu32 " RSSI=%d TTL=%u SALTOS=%u\n",
           pacotes_recebidos, rssi, ttl, saltos);

  int len = snprintf((char *)buffer, preferred_size,
                     "seq=%" PRIu32 " rssi=%d ttl=%u saltos=%u",
                     pacotes_recebidos, rssi, ttl, saltos);

  coap_set_header_content_format(response, TEXT_PLAIN);
  coap_set_payload(response, buffer, len);
}

RESOURCE(res_experiment,
         "title=\"TCC Experiment\";rt=\"Text\"",
         res_get_handler,
         NULL,
         NULL,
         NULL);