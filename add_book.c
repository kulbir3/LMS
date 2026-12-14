# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <errno.h>
# include "myfunctions.h"

void add_book(){
  FILE *ptr, *ptr1;
    int temp_cpy;
    char temp_na[30], temp_au[20],temp_ge[100];
    char buf[256], temp_id[20], copies[20];
   
    ptr1 = fopen("Book.txt","r");
    if(ptr1 == NULL){
      ptr1 = fopen("Book.txt","w");
    }
  
     printf("Enter Book Id: ");
     if (!read_line(b.id, sizeof(b.id))) {
      print_error("Book ID is required.");
      return;
     }
     if(!valid_id(b.id)){
      print_error("Book ID must contain digits only.");
      return;
     }

     while(fgets(buf, sizeof(buf), ptr1)){
      if(sscanf(buf, "Id:%[^|]|Name:%[^|]|Author:%[^|]|Genre:%[^|]|Copies:%d",temp_id, temp_na, temp_au, temp_ge, &temp_cpy) == 5){
        if(strcmp(b.id,temp_id)==0){
          print_error("Book ID already exists.");
          fclose(ptr1);
          return;
       } 
     }
  }
     
     ptr = fopen("Book.txt","a");
     if(ptr == NULL){
      printf("Error opening file!\n");
      return;
     }
     
     printf("Enter Book name: ");
     if (!read_line(b.name, sizeof(b.name))) {
      print_error("Book name is required.");
      fclose(ptr);
      return;
     }
     if(!valid_name(b.name)){
      print_error("Book name must start with a letter and contain only letters and spaces.");
      fclose(ptr);
      return;
     }

     printf("Enter Author name: ");
     if (!read_line(b.author, sizeof(b.author))) {
      print_error("Author name is required.");
      fclose(ptr);
      return;
     }
     if(!valid_name(b.author)){
      print_error("Author name must start with a letter and contain only letters and spaces.");
      fclose(ptr);
      return;
     }

     printf("Enter Book genre: ");
     if (!read_line(b.genre, sizeof(b.genre))) {
      print_error("Genre is required.");
      fclose(ptr);
      return;
     }
     if(!valid_genre(b.genre)){
      print_error("Genre must start with a letter and contain only letters, spaces, and hyphens.");
      fclose(ptr);
      return;
     }

     printf("Enter book copies: ");
     if (!read_line(copies, sizeof(copies))) {
      print_error("Copies must be a whole number greater than zero.");
      fclose(ptr);
      return;
     }
     errno = 0;
     char *copy_end;
     long copy_count;
     copy_count = strtol(copies, &copy_end, 10);
     if (errno != 0 || *copy_end != '\0' || copy_count < 1 || copy_count > 100000) {
      print_error("Copies must be a whole number greater than zero.");
      fclose(ptr);
      return;
     }
     b.cpy = (int)copy_count;

     fprintf(ptr, "Id:%s|Name:%s|Author:%s|Genre:%s|Copies:%d\n",b.id, b.name, b.author, b.genre, b.cpy);

     fclose(ptr);
     print_success("Book added successfully.");

     }
    