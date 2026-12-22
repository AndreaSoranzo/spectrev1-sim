#include "check.h"

/* TODO, con Memory + Cache(mem):
   - cache_read su indirizzo mai scritto -> miss, valore = 0 (memoria azzerata)
   - cache_write(addr, 42) poi cache_read(addr) -> hit, valore = 42
   - cache_write scrive anche in Memory (write-through): verificabile con
     memory_read diretto sulla stessa cella
   - due indirizzi nella stessa linea -> il secondo accesso e' hit
   - due indirizzi in linee diverse -> il secondo e' miss
   - cache_flush poi cache_read -> di nuovo miss, ma il VALORE resta corretto
     (viene ricopiato da Memory, che non e' stata toccata dal flush)
   - cache_probe non modifica mai lo stato */

int main(void)
{
    if (failures == 0) printf("test_cache: TODO\n");
    return failures;
}
