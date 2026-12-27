#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

typedef struct User{
    char name[50];
    char email[50];
    char password[50];
} User;

typedef struct Acc{
    int acc_no;
    char owner_name[50];
    char owner_email[50];
    double balance;
} Account;

// Function for cleaning buffer/memory
void clearBuffer(void){
    int c;
    while((c = getchar()) != '\n' && c != EOF){
        continue;
    }
}

// Function for ignoring newlines '\n' from user's given data
void readLine(char *buffer, int size){
    if(fgets(buffer, size, stdin) != NULL){
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// Function for email validation, Returning 0 for invalid email and 1 for valid email
int isValidEmail(const char *email){
    if(email == NULL){
        printf("Invalid Email\n");
        return 0;
    }

// Searching for '@' in email   
    const char *at = strchr(email, '@');

// Must have '@', cannot be a fist character, cannot be twice in the email
    if(at == NULL || at == email || strchr(at + 1, '@') != NULL){
        printf("Email must have @ before domain!\n");
        return 0;
    }
// Searching for '.', after '@' character
    const char *dot = strchr(at + 1, '.');
    // Must have '.', cannot be right after '@', and cannot be the very last character
    if(dot == NULL || dot == at + 1 || *(dot + 1) == '\0'){
        printf("Email must have '.' right after '@'\n");
        return 0;
    }

// Searching for spaces anywhere in email and preventing '|'
    if(strchr(email, ' ') != NULL || strchr(email, '|') != NULL){
        printf("Email must not have any spaces in it!");
        return 0;
    }

    return 1;
}



// Function for Password Validation, returning 0 for invalid and 1 for valid passwords
int isValidPassword(const char *password){
    
    if(password == NULL){
        printf("Invalid Password!\n");
        return 0;
    }

// Checking password length
    if(strlen(password) < 8){
        printf("Password must contains atleast 8 characters!\n");
        return 0;
    }
// Reject spaces and '|' delimiter used in user.txt
      if(strchr(password, ' ') != NULL || strchr(password, '|') != NULL){
          printf("Password must not contain spaces or '|' in it!\n");
          return 0;
        }

  int hasDigit = 0;
  int hasSpecialChar = 0;
  for(int i = 0; password[i] != '\0'; i++){
    unsigned char ch = (unsigned char)password[i];

// Checking for digits and special characters
    if(isdigit(ch)){
        hasDigit = 1;
    } else if(!isalnum(ch)){
        hasSpecialChar = 1;
    } 
}


    if(!hasDigit || !hasSpecialChar){
        printf("Password must have 1 digit and 1 special character!\n");
        return 0;
    }

  return (hasDigit && hasSpecialChar);
}


// Function for searching email from users.txt (returns 1 if found and 0 if not)
int searchEmail(const char *email){

    if(email == NULL){
        return 0;
    }

    FILE *fptr = fopen("users.txt", "r");
    if(fptr == NULL){
        return 0;
    }

    char line[200];
    User temp;

    while(fgets(line, sizeof(line), fptr) != NULL){
        // Parsing name|email|password
        if(sscanf(line, "%49[^|]|%49[^|]|%49[^\n]", temp.name, temp.email, temp.password) == 3){
            if(strcmp(temp.email, email) == 0){
                fclose(fptr);
                return 1;
            }
        }
    }
    fclose(fptr); 
    return 0;
}

// Function for User Signup
void signupUser(void){
    User newUser;

    printf("\n\n ===== SIGN UP ===== \n\n");
    // 1. Read and Validate Username, cannot be empty or contain '|'
    while(1){
    printf("Enter Full Name: ");

    readLine(newUser.name, sizeof(newUser.name));

    if(strlen(newUser.name) == 0 || strchr(newUser.name, '|') != NULL){
        printf("Name cannot be empty or contains '|'. Try Again!\n");
        continue;
    }
    break;

}
    //2. Read and Validate Email + check if it already in users.txt
while(1){
    printf("Enter Email: ");
    readLine(newUser.email, sizeof(newUser.email));

    if(!isValidEmail(newUser.email)){
        printf("Invalid email format. Try Again!\n");
        continue;
    }

    if(searchEmail(newUser.email)){
        printf("User already exists. Log in instead!\n");
        return;
    }
    break;
}

    //3. Read and Validate Password
while(1){
    printf("Enter Password: ");
    readLine(newUser.password, sizeof(newUser.password));

    if(isValidPassword(newUser.password)){
        break;
    }
}

// Append User to file
FILE *fptr;
fptr = fopen("users.txt", "a");
    if(fptr == NULL){
        printf("Error could not open data file for saving.\n");
        return;
    }
    fprintf(fptr, "%s|%s|%s\n", newUser.name, newUser.email, newUser.password);
    fclose(fptr);

    printf("\n[SUCCESS] Account Registered! You can now log in.\n");
}

// Authenticate user against users.txt file (1 if found, and 0 if not)
int loginUser(User *loggedInUser){

    if(loggedInUser == NULL){
        return 0;
    }
    char email[50];
    char password[50];

    printf("\n\n ===== LOG IN ===== \n\n");
    printf("Enter Email: ");
    readLine(email, sizeof(email));

    printf("Enter Password: ");
    readLine(password, sizeof(password));

FILE *fptr;
fptr = fopen("users.txt", "r");
    if(fptr == NULL){
        printf("No registered user found, please Signup first!\n");
        return 0;
    }

char line[200];
User temp;

while(fgets(line, sizeof(line), fptr) != NULL){
    if(sscanf(line, "%49[^|]|%49[^|]|%49[^\n]", temp.name, temp.email, temp.password) == 3){
        if(strcmp(temp.email, email) == 0){
            if(strcmp(temp.password, password) == 0){
                *loggedInUser = temp;
                fclose(fptr);
                return 1;
            }
            else{
               // Password retry logic
                for(int attempts = 0; attempts < 3; attempts++){
                    if(strcmp(temp.password, password) == 0){
                        *loggedInUser = temp;
                        fclose(fptr);
                        return 1;
                    } 
                    int triesLeft = 2 - attempts;
                    if(triesLeft > 0){
                        printf("\n\nInvalid Password! (%d attempts left)\n\nEnter Password Again: ", triesLeft);
                        readLine(password, sizeof(password));
                    }
                        
                }
                printf("Too Many Wrong Attemts!\n");
                fclose(fptr);
                return 0;
            }
        }
    }
}
    fclose(fptr);
    printf("Account not found. Please Sing Up first!\n");
    return 0;
}

// Funtion for loading accounts from accounts.txt into dynamic memory on heap
Account* loadAccounts(int *count, int *capacity){
    *count = 0;
    *capacity = 2; // starting small so when more memory needed, reallocation triggers

    Account *list = (Account*)malloc((*capacity) * sizeof(Account));
    if(list == NULL){
        printf("Memory Allocation Failed!\n");
        exit(1);
    }
        
        FILE *fptr;
        fptr = fopen("accounts.txt", "r");
        if(fptr == NULL){
            return list;
        }
        char line[256];
        Account temp;

        while(fgets(line, sizeof(line), fptr) != NULL){
            if(sscanf(line, "%d|%49[^|]|%49[^|]|%lf", &temp.acc_no, temp.owner_name, temp.owner_email, &temp.balance) == 4){
                if(*count == *capacity){
                    *capacity *= 2;

                Account *resized = (Account*)realloc(list, (*capacity) * sizeof(Account));
                if(resized == NULL){
                    printf("Memory Reallocation Failed!\n");
                    free(list);
                    fclose(fptr);
                    exit(1);
                }

                list = resized;

                }
                list[*count] = temp;
                (*count)++;
            }
        }
    
    fclose(fptr);
    return list;

}

// Function for storing updated accounts from RAM to accounts.txt
void saveAccounts(Account *list, int count){
    
    FILE *fptr;
    fptr = fopen("accounts.txt", "w");
    if(fptr == NULL){
        printf("Something went wrong while opening accounts.txt\n");
        return;
    }

    for(int i = 0; i < count - 1; i++){ // Printing accounts to file (acc_no|name|email|balance)
        fprintf(fptr, "%d|%s|%s|%.2f\n", list[i].acc_no, list[i].owner_name, list[i].owner_email, list[i].balance);
    }

    fclose(fptr);
}

// Function for finding user account from the accounts.txt file
Account* findUserAccount(Account *list, int count, const char *email){
    
    if(list == NULL || email == NULL){
        return NULL;
    }
    for(int i = 0; i < count; i++){
        if(strcmp(list[i].owner_email, email) == 0){
            return &list[i];
        }
    }
    return NULL;
}

// Post-login dashboard: auto-creates 1 account per user and handles View, Deposit, Withdraw, Logout
void bankDashboard(User *currentUser){
    
    if(currentUser == NULL){
        return;
    }

    int count = 0;
    int capacity = 0;

    Account *accounts = loadAccounts(&count, &capacity);

     // Check if this user already has their single account; if not, create it automatically
     Account *userAcc = findUserAccount(accounts, count, currentUser->email);
    if(userAcc == NULL){
        if(count == capacity){
            capacity *= 2;
            Account *resized = (Account*)realloc(accounts, capacity * sizeof(Account));
            if(resized == NULL){
                printf("Memory Reallocation Failed!\n");
                free(accounts);
                return;
            }
            accounts = resized;
        }

        Account newAcc;
        newAcc.acc_no = (count == 0) ? 1001 : accounts[count - 1].acc_no + 1;
        strcpy(newAcc.owner_name, currentUser->name);
        strcpy(newAcc.owner_email, currentUser->email);
        newAcc.balance = 0.0;
        
        accounts[count] = newAcc;
        count++;
        saveAccounts(accounts, count);

         // Point userAcc to the newly added account in the heap array
         userAcc = &accounts[count -1];
         printf("\nNew bank account (#%d) created automatically for your profile!\n", userAcc->acc_no);

         
        }
        
        int choice;
         // Bank Dashboard
    while(1){
        printf("\n\n ===== BANK DASHBOARD (%s) ===== \n\n", currentUser->name);
        printf("1. View Account Details\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Logout\n");
        printf("\n Select an option: ");

        if(scanf("%d", &choice) != 1){
            printf("Invalid input! Enter a number: ");
            clearBuffer();
            continue;
        }
        clearBuffer();

        // Account details if user choose 1
        if(choice == 1){
            printf("\n\n ===== MY ACCOUNT DETAILS ===== \n\n");
            printf("Account No: %d\n", userAcc->acc_no);
            printf("Holder Name: %s\n", userAcc->owner_name);
            printf("Holder Email: %s\n", userAcc->owner_email);
            printf("Balance: %.2f\n", userAcc->balance);
        }

        // Account details if user choose 2
        else if(choice == 2){
            double amount;
            printf("Enter amount to deposit: ");
            if(scanf("%lf", &amount) != 1 || amount <= 0){
                printf("Invalid Amount! Deposit must be greater than 0\n");
                clearBuffer();
                continue;
            }
            clearBuffer();
            userAcc->balance += amount;
            saveAccounts(accounts, count);
            printf("[SUCCESS] Deposited %.2f | Updated Balance: %.2f", amount, userAcc->balance);
        }

        // Account details if user choose 3
        else if(choice == 3){
             double amount;
            printf("Enter amount to withdraw: ");
            if(scanf("%lf", &amount) != 1 || amount <= 0){
                printf("Invalid Amount! Withdrawl must be greater than 0\n");
                clearBuffer();
                continue;
            }
            clearBuffer();
            if(amount > userAcc->balance){
                printf("[ERROR] Insuficient Balance! Available: %.2f", userAcc->balance);
            }
            else{
                userAcc->balance -= amount;
                saveAccounts(accounts, count);
                printf("[SUCCESS] Withdrew %.2f | Updated Balance: %.2f", amount, userAcc->balance);
            }
        }

        // Account details if user choose 4
        else if(choice == 4){
            saveAccounts(accounts, count);
            free(accounts);  // Release heap memory before returning to login menu
            printf("Logged Out Successfully!\n");
            break;
        }

        // Account details if user choose wrong option
        else{
            printf("Invalid Option! Choose 1,2,3 or 4\n");
        }

    }
    

}

int main(void){

    int choice;
    User currentUser;
    while(1){
        printf("\n ===== Bank Management Application ===== \n");
        printf("\n1. Login\n");
        printf("2. Signup\n");
        printf("3. Exit\n");
        printf("\nSelect an option: ");


        if(scanf("%d", &choice) != 1){
            clearBuffer();
            printf("Invalid Input!\n");
            continue;
        }

        clearBuffer();
        if(choice == 1){
            printf("Login screen coming soon...\n");
        fflush(stdout);
        Sleep(1500);
            if(loginUser(&currentUser)){
                printf("\nWelcome Back %s!\n\n", currentUser.name);
                printf("dashboard screen coming soon...");
                fflush(stdin);
                Sleep(1500); // Timeout of 1.5s
                // Dashboard Screen
                bankDashboard(&currentUser);
            }
            break;
        } 
        
        else if(choice == 2){
            printf("Signup screen coming soon... \n");
            fflush(stdout);
            Sleep(1500);
            signupUser();
            break;
        } 

        else if(choice == 3){
            printf("Good Bye! Have a nice day :)\n");
            break;
        } 
        
        else{
            printf("Something Went Wrong\n");
            break;
        }
        
    }
    return 0;
}