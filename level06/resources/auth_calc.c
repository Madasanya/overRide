#include <stdio.h>
#include <string.h>

int auth(char *param_1, unsigned int param_2)
{
   size_t sVar1;
   unsigned int uVar2;
   int local_18;
   unsigned int local_14;
   
   sVar1 = strcspn(param_1,"\n");
   param_1[sVar1] = '\0';
   sVar1 = strnlen(param_1,0x20);
   if ((int)sVar1 < 6) {
      uVar2 = 1;
   }
   else {
      if (0) {
         puts("\x1b[32m.---------------------------.");
         puts("\x1b[31m| !! TAMPERING DETECTED !!  |");
         puts("\x1b[32m\'---------------------------\'");
         uVar2 = 1;
      }
      else {
         local_14 = ((int)param_1[3] ^ 0x1337U) + 0x5eeded;
         for (local_18 = 0; local_18 < (int)sVar1; local_18 = local_18 + 1) {
            if (param_1[local_18] < ' ') {
               return 1;
            }
            local_14 = local_14 + ((int)param_1[local_18] ^ local_14) % 0x539;
         }
         printf("Serial: %u\n", local_14);
         return 0;
      }
   }
   return uVar2;
}

void main(void)
{
    int n;
    char name[32];
    printf("Enter a name: \n");
    fgets(name, 0x20, stdin);
    printf("Name: %s", name);
    int ret = auth(name, n);
    if (ret != 0)
    {
        printf("Bad Name \n");
    }
}
