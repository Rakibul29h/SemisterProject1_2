#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include <time.h>
const char* fName="demo2.dat";
typedef struct {
    long long accountNo;
    char name[60];
    char nid[40];
    char date[30];
    long long number;
    char address[100];
    int pin;
    float balance;

}Account;
void profile();
void transferto(long long x,float m);
void transfer();
void forget();
void clearEnterB();
void details();
void clearbuffer(char A[]);
long long generateAccountNo(long long a);
void LogIn();
void Register();
void DepositeMoney();
void WithdrawMoney();
void CheckBalance();
void ActiveAccount();
void changePin();
int main()
{
    srand(time(0));

    while(1)
    {
    int option;
     printf("\n-----------------------------------------------------------------\n");
    printf("\n\t\t Welcome to Banking System\n");  
    printf("\n\n1.Register");
    printf("\n2.Deposite Money");
    printf("\n3.Withdraw Money");
    printf("\n4.Transfer Money");
    printf("\n5.Check Balance");
    printf("\n6.Forget Account/PIN");
    printf("\n7.Change PIN");
    printf("\n8.Profile");
    printf("\n0.Exit.\n");
    printf("\nChoose a Option: ");
    scanf("%d",&option);
    switch (option)
    {
    
    case 1:
        Register();
        break;
    case 2:
        DepositeMoney();
        break;
    
    case 3:
        WithdrawMoney();
        break;
    
    case 4:
        transfer();
        break;
    
    case 5:
        CheckBalance();
        break;
    
    case 6:
        forget();
        break;
    case 7:
       changePin();
        break;
    case 8:
       profile();
        break;
    case 0:
        return 0;
        break;
    
    default:
        printf("Please choose a valid option.\n");
        break;
    }
    }
    return 0;
}

void Register()
{   
    long long number;
    Account acc;
    FILE *file =fopen(fName,"ab+");
    if(file==NULL)
    {
        printf("Unexpected error to open account file.");
        return ;
    }
    char c;
    clearEnterB();
    printf("Enter your Name: ");
    fgets(acc.name,sizeof(acc.name),stdin);
    clearbuffer(acc.name);
    printf("Enter your Date of birth(Date-Month-Year): ");
    fgets(acc.date,sizeof(acc.date),stdin);

    clearbuffer(acc.date);
    printf("Enter your NID NO: ");
    fgets(acc.nid,sizeof(acc.nid),stdin);
    clearbuffer(acc.nid);
    printf("Enter your Contact Number: ");
    scanf("%lld",&number);
    acc.number=number;
    printf("Enter your PIN: ");
    scanf("%d",&acc.pin);
    char d;
    clearEnterB();
    printf("Enter your Address: ");
    fgets(acc.address,sizeof(acc.address),stdin);
    clearbuffer(acc.address);
    acc.accountNo=generateAccountNo(number);
    acc.balance=0.0;
    fwrite(&acc,sizeof(acc),1,file);
    fclose(file);
    printf("Account created successfully!\n");  
    printf("Your Account Number is %lld .\n",acc.accountNo);
    printf("Remember your account number and PIN for LOG IN.");
    return ;

}

void DepositeMoney()
{   
        printf("\n\t\tYou are in DEPOSITE Portal\n");
    printf("\t__________________________________________________________________\n\n");
    Account accW;

    float money;
    long long acc_no;
    int pin;
    FILE *file=fopen(fName,"rb+");

    printf("Enter your account NO: ");
    scanf("%lld",&acc_no);
        printf("Deposite Money: ");
    scanf("%f",&money);
    printf("Enter your PIN: ");
    scanf("%d",&pin);
    while(fread(&accW,sizeof(accW),1,file))
    {
        if(accW.accountNo==acc_no && accW.pin==pin)
        { 
            accW.balance+=money;       
            fseek(file,-sizeof(accW),SEEK_CUR);
            fwrite(&accW,sizeof(accW),1,file);
            fclose(file);
            printf("Successfully deposited %0.2f TK. New balance %0.2f TK.\n",money,accW.balance);
            return;
        }
    }
    fclose(file);
    printf("Invalid PIN or Account No\n");
    return ;
}

void WithdrawMoney()
{
    Account accW;
    long long acc_no;
    int pin;
    float money;
    FILE *file=fopen(fName,"rb+");
        printf("\n\t\tYou are in Withdraw Portal\n");
    printf("\t__________________________________________________________________\n\n");
     printf("Enter your account NO: ");
    scanf("%lld",&acc_no);
    printf("Withdraw Money: ");
    scanf("%f",&money);
     printf("Enter your PIN: ");
    scanf("%d",&pin);
    while(fread(&accW,sizeof(accW),1,file))
    {
        if(accW.accountNo==acc_no && accW.pin==pin)
        { 
            if(accW.balance>=money)
            {
             accW.balance-=money;       
            fseek(file,-sizeof(accW),SEEK_CUR);
            fwrite(&accW,sizeof(accW),1,file);   
            printf("Successfully Withdraw %0.2f TK. New balance %0.2f TK.\n",money,accW.balance);
            fclose(file);
            return ;
            }else{
                printf("Insufficient money to your account.\n");
                fclose(file);
                return;
            }
 
        }
    }
    fclose(file);
    printf("Invalid PIN or Account No\n");
    return ;
}
void CheckBalance()
{
     Account accW;
    int pin;
    long long acc_no;
    FILE *file=fopen(fName,"rb+");
    if(file==NULL)
    {
        printf("\nUnable to open file!");
    }
        printf("\n\t\tYou are in BALANCE CHECKING Portal\n");
    printf("\t__________________________________________________________________\n\n");
    printf("Enter your account NO: ");
    scanf("%lld",&acc_no);
    printf("Enter your PIN: ");
    scanf("%d",&pin);
    while(fread(&accW,sizeof(accW),1,file))
    {
        if(accW.accountNo==acc_no && accW.pin==pin)
        {   
            printf("Your Balance is %0.2f TK.",accW.balance);

            fclose(file);
            return;
        }

    }
    fclose(file);
    printf("Invalid PIN or Account No\n");

    return ;
}

long long generateAccountNo(long long a)
{
         int random = 1 + rand() % 9;
        long long account=(a*10)+random;
        return account;

}


void forget()
{
    Account accW;
    char nid[40];

    FILE *file=fopen(fName,"rb+");
    printf("\n\t\tYou are in RECOVERY ACCOUNT Portal\n");
    printf("\t_________________________________\n\n");
    char c;
    clearEnterB();
    printf("Enter your NID NO: ");
    fgets(nid,sizeof(nid),stdin);
    clearbuffer(nid);
    while(fread(&accW,sizeof(accW),1,file))
    {
        if(strcmp(accW.nid,nid)==0)
        {   
            printf("Your account No: %lld\n",accW.accountNo);
            int pin1;
            printf("Enter your new PIN: ");
            scanf("%d",&accW.pin);
            fseek(file,-sizeof(accW),SEEK_CUR);
            fwrite(&accW,sizeof(accW),1,file);   
            printf("Successfully Update PIN \n");
            fclose(file);
            return;
         }

    }    
    fclose(file);
    printf("Invalid NID NO\n");
    return;
}

void changePin()
{
 Account accW;
    int pin;
    int new_pin;
    long long acc_no;
    FILE *file=fopen(fName,"rb+");
    if(file==NULL)
    {
        printf("\nUnable to open file!");
    }
        printf("\n\t\tYou are in PIN CHANGING Portal\n");
    printf("\t__________________________________________________________________\n\n");
    printf("Enter your account NO: ");
    scanf("%lld",&acc_no);
    printf("Enter your current PIN: ");
    scanf("%d",&pin);
    printf("Enter your New PIN: ");
    scanf("%d",&new_pin);
    while(fread(&accW,sizeof(accW),1,file))
    {
        if(accW.accountNo==acc_no && accW.pin==pin)
        {   
            accW.pin=new_pin;      
            fseek(file,-sizeof(accW),SEEK_CUR);
            fwrite(&accW,sizeof(accW),1,file);   
            printf("Successfully Update your PIN");
            fclose(file);
            return;
        }

    }
    fclose(file);
    printf("Invalid PIN or Account No\n");

    return ;
}
void clearEnterB() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}
void clearbuffer(char A[])
{
    int loc=strcspn(A,"\n");
    A[loc]='\0';
}

void transfer()
{
     Account accW;
    long long acc_no1,acc_no2;
    float money;
    int pin;
    FILE *file=fopen(fName,"rb+");
    printf("\n\t\tYou are in Money TRANSFERING Portal\n");
    printf("\t_____________________________________________\n\n");
    clearEnterB();
    printf("Enter your account no: ");
    scanf("%lld",&acc_no1);
    printf("Tranfer to (account No): ");
    scanf("%lld",&acc_no2);
    printf("Money: ");
    scanf("%f",&money);
    printf("Enter your PIN: ");
    scanf("%d",&pin);
    while(fread(&accW,sizeof(accW),1,file))
    {
       if(accW.accountNo==acc_no1 && accW.pin==pin )
       {
            if(money<=accW.balance)
            {
            accW.balance+=money;       
            fseek(file,-sizeof(accW),SEEK_CUR);
            fwrite(&accW,sizeof(accW),1,file);
            fclose(file);
                transferto(acc_no2,money);
            printf("Balance transfer of %0.2f TK successfully Transfered form %lld to %lld",money,acc_no1,acc_no2);
                return;
            }else{
                printf("\nInsufficient Balance!\n");
                fclose(file);
                return;
            }
       }
    }    
    fclose(file);
    printf("PIN or Account No is Invalid\n");
    return;
}

void transferto(long long x,float m)
{
  Account accT;
  FILE *file=fopen(fName,"rb+");
  while(fread(&accT,sizeof(accT),1,file))
    {
       if(accT.accountNo==x)
       {
           
           accT.balance+=m;       
            fseek(file,-sizeof(accT),SEEK_CUR);
            fwrite(&accT,sizeof(accT),1,file);
            fclose(file);
            return;
       }
    }    
    fclose(file);
    printf("\nThe Account in which you want to transfer does not found.\n");
    return;
}

void profile()
{
     Account accW;
    int pin;
    long long acc_no;
    FILE *file=fopen(fName,"rb+");
    if(file==NULL)
    {
        printf("\nUnable to open file!");
    }
        printf("\n\t\tYou are in PROFILE Portal\n");
    printf("\t__________________________________________________________________\n\n");
    printf("Enter your account NO: ");
    scanf("%lld",&acc_no);
    printf("Enter your PIN: ");
    scanf("%d",&pin);
    while(fread(&accW,sizeof(accW),1,file))
    {
        if(accW.accountNo==acc_no && accW.pin==pin)
        {   
                printf("\n\tDETAILS:\n");
                printf("Name: %s\n",accW.name);
                printf("Account No: %lld\n",accW.accountNo);
                printf("Date of Birth: %s\n",accW.date);
                printf("Address: %s\n",accW.address);
                printf("Contact Number 0%lld\n",accW.number);
                fclose(file);
                return ;
        }

    }
    fclose(file);
    printf("Invalid PIN / Account No.\n");

    return ;
}
