# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include "myfunctions.h"

  void add_user(){
    FILE *file, *ptr, *ptr1, *ptr2;
    long long temp_num;
    char temp_na[30], temp_em[50], buf[256],temp_id[20],number[100];

   ptr = fopen("user.txt","r");
   if(ptr == NULL){
    ptr = fopen("user.txt","w");
    }
     printf("Enter User id: ");
     if (!read_line(u.id, sizeof(u.id))) {
      print_error("User ID is required.");
      fclose(ptr);
      return;
     }
     if(!valid_id(u.id)){
      print_error("User ID must contain digits only.");
      fclose(ptr);
      return;
     }

    while(fgets(buf, sizeof(buf), ptr)){
      if(sscanf(buf, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",temp_id, temp_na, temp_em, &temp_num) == 4){
        if(strcmp(u.id, temp_id)==0){
        print_error("User ID already exists.");
        fclose(ptr);
        return;
      }
    }
  }

    file = fopen("user.txt","a");
    if(file == NULL){
        printf("Error!");
        return;
    }
    printf("Enter User name: ");
    if (!read_line(u.user_name, sizeof(u.user_name))) {
      print_error("User name is required.");
      fclose(file);
      return;
    }
    if(!valid_name(u.user_name)){
      print_error("Name must start with a letter and contain only letters and spaces.");
      fclose(file);
      return;
    }

    ptr1 = fopen("user.txt","r");
    printf("Enter User email: ");
    if (!read_line(u.email, sizeof(u.email))) {
      print_error("Email is required.");
      fclose(ptr1);
      return;
    }

    if(!valid_email(u.email)){
      print_error("Enter a valid email, for example name@example.com.");
      fclose(ptr1);
      return;
    }
    
     while(fgets(buf, sizeof(buf), ptr1)){
      if(sscanf(buf, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",temp_id, temp_na, temp_em, &temp_num) == 4){
        if(strcmp(u.email, temp_em) == 0){
        print_error("Email already exists.");
        fclose(ptr1);
        return;
      }
    }
  }
  
    ptr2 = fopen("user.txt","r");
    printf("Enter User number: ");
    if (!read_line(number, sizeof(number))) {
      print_error("Phone number is required.");
      fclose(ptr2);
      return;
    }

    if(!valid_num(number)){
      print_error("Phone number must be 10 digits and start with 9.");
      fclose(ptr2);
      return;
    }
   u.number = atoll(number);
    while(fgets(buf, sizeof(buf), ptr2)){
      if(sscanf(buf, "Id:%[^|]|Name:%[^|]|Email:%[^|]|Number:%lld",temp_id, temp_na, temp_em, &temp_num) == 4){
        if(u.number == temp_num){
        print_error("Phone number already exists.");
        fclose(ptr2);
        return;
      }
    }
  }

    fprintf(file, "Id:%s|Name:%s|Email:%s|Number:%lld\n",u.id, u.user_name, u.email, u.number);

    fclose(file);
    print_success("User added successfully.");
  }
