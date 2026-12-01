#include "contiki.h"
#include "sys/log.h"
#include "sys/etimer.h"
#include "net/ipv6/uip-ds6.h"
#include "net/ipv6/uip-ds6-nbr.h"

#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

PROCESS(contiki_ng_br, "Contiki-NG Border Router");
AUTOSTART_PROCESSES(&contiki_ng_br);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  static struct etimer et;
  PROCESS_BEGIN();
  LOG_INFO("Contiki-NG Border Router started\n");
  while (1)
  {
    etimer_set(&et, CLOCK_SECOND * 30);
    PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&et));
    uip_ds6_nbr_t *nbr = uip_ds6_nbr_head();
    if (nbr == NULL)
    {
      LOG_INFO("Nenhum vizinho conectado\n");
    }
    else
    {
      LOG_INFO("=== Vizinhos RPL ===\n");
      while (nbr != NULL)
      {
        LOG_INFO("  Vizinho: ");
        LOG_INFO_6ADDR(&nbr->ipaddr);
        LOG_INFO_("\n");
        nbr = uip_ds6_nbr_next(nbr);
      }
    }
  }
  PROCESS_END();
}