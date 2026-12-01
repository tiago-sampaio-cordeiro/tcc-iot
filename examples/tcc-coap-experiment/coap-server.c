#include "contiki.h"
#include "coap-engine.h"
#include "sys/log.h"

#define LOG_MODULE "CoAP-Server"
#define LOG_LEVEL LOG_LEVEL_INFO

extern coap_resource_t res_experiment;

PROCESS(coap_server_process, "TCC CoAP Server");
AUTOSTART_PROCESSES(&coap_server_process);

PROCESS_THREAD(coap_server_process, ev, data)
{
  PROCESS_BEGIN();
  PROCESS_PAUSE();

  LOG_INFO("TCC CoAP Server iniciado\n");
  LOG_INFO("Canal: %d\n", IEEE802154_CONF_DEFAULT_CHANNEL);

  coap_activate_resource(&res_experiment, "test/experiment");

  LOG_INFO("Recurso ativado em: coap://[addr]/test/experiment\n");

  while(1) {
    PROCESS_WAIT_EVENT();
  }

  PROCESS_END();
}
