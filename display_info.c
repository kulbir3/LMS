# include <stdio.h>
# include "myfunctions.h"

    void display_info(){
        char choice[8], buf[256];
        printf("Enter b/B to display books or u/U to display users: ");
        if (!read_line(choice, sizeof(choice))) {
            print_error("Choice is required.");
            return;
        }

        if(choice[0] == 'b' || choice[0] == 'B'){
            FILE *ptr = fopen("Book.txt","r");
            if(ptr == NULL){
                printf("Error opening file!");
                return;
            }
            while(fgets(buf, sizeof(buf), ptr)){
               if(sscanf(buf, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|Copies:%d",b.id, b.name ,b.author, b.genre, &b.cpy) != EOF){
                printf("ID:%-10s Name:%-20s Author:%-20s Genre:%-15s Copies:%d\n",b.id, b.name, b.author, b.genre, b.cpy);
               }
            }
            fclose(ptr);

      }
             else if(choice[0] == 'u' || choice[0] == 'U'){
                FILE *ptr1 = fopen("user.txt","r");
                if(ptr1 == NULL){
                    printf("Error opening file!");
                    return;
                }
                while(fgets(buf, sizeof(buf), ptr1)){  
                    if(sscanf(buf, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",u.id,u.user_name,u.email,&u.number) == 4){
                    printf("ID:%s Name:%s Email:%s Number:%lld\n",u.id, u.user_name, u.email, u.number);
               
                }
             }
             fclose(ptr1);
            }
            else{
                printf("Invalid choice!\n");
            }
            
}
