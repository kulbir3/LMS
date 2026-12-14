#include <stdio.h>
#include <stdlib.h>
#include "myfunctions.h"

book b;
user u;

typedef enum MenuChoice{
   Add_book = 1,
   Add_user,
   Display_info,
   Issue_book,
   Return_book,
   Search_book,
   Remove_user,
   Search_user,
   exit_program
} MenuChoice;
book b;
user u;

int main(){
   int choice;

   while (1){
      print_header("Library Management System");
      printf("  1. Add book\n");
      printf("  2. Add user\n");
      printf("  3. Display information\n");
      printf("  4. Issue book\n");
      printf("  5. Return book\n");
      printf("  6. Search book\n");
      printf("  7. Remove user\n");
      printf("  8. Search user\n");
      printf("  9. Exit\n");
      printf("\n");

      if (!read_int("Enter your choice", &choice)) {
         if (choice == -1)
            break;
         print_error("Please enter a number from 1 to 9.");
         pause_screen();
         continue;
      }
      if (choice < 1 || choice > 9) {
         print_error("Please enter a number from 1 to 9.");
         pause_screen();
         continue;
      }

      MenuChoice menuChoice = (MenuChoice)choice;

      switch (menuChoice){
      case Add_book:
         add_book();
         break;

      case Add_user:
         add_user();
         break;

      case Display_info:
         display_info();
         break;

      case Issue_book:
         issue_book();
         break;

      case Return_book:
         return_book();
         break;

      case Search_book:
         search_book();
         break;

      case Remove_user:
         remove_user();
         break;

      case Search_user:
         search_user();
         break;

      case exit_program:
         Exit();
         break;

      default:
         print_error("Invalid choice.");
      }
      if (choice != exit_program)
         pause_screen();
   }

   return 0;
}
