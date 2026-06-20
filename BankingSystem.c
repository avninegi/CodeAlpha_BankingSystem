#include<stdio.h>
#include<stdlib.h>
struct bank {
    int accno;
    char name[50];
    float balance;
};
void createAcc(){
    struct bank b;
    FILE *fp;
    fp = fopen("bank.dat" , "wb");
    printf(" enter account number : ");
    scanf("%d" , &b.accno);
     printf(" enter name : ");
    scanf("%s" , b.name);
     printf(" enter initial balance : ");
    scanf("%f" , &b.balance);
    fwrite(&b , sizeof(b) , 1 , fp);
    fclose(fp);
    printf(" account created successfully\n");
}
void deposit(){
    struct bank b;
    FILE *fp;
    float amount;
    fp = fopen("bank.dat" , "rb");
    if(fp == NULL){
        printf(" no account found \n");
        return;
    }
    fread(&b , sizeof(b) , 1 , fp);
    fclose(fp);
    printf("enter the amount to deposit : ");
    scanf("%f" , &amount);
    b.balance = b.balance + amount;
    fp = fopen("bank.dat" , "wb");
    fwrite(&b , sizeof(b) , 1 , fp);
    fclose(fp);
    printf("amount deposited successfully \n");
}
void withdraw(){
    struct bank b;
    FILE *fp;
    float amount;
    fp = fopen("bank.dat" , "rb");
    if(fp == NULL){
        printf(" no account found \n");
        return;
    }
    fread(&b , sizeof(b) , 1 , fp);
    fclose(fp);
    printf("enter amount to withdraw : ");
    scanf("%f" , &amount);
    if(amount > b.balance){
        printf(" insufficient balance \n");
        return;
    }
    b.balance = b.balance - amount;
    fp = fopen("bank.dat" , "wb");
    fwrite(&b , sizeof(b) , 1 , fp);
    fclose(fp);
    printf(" withdrawl succesful \n");
}
void checkbalance(){
    struct bank b;
    FILE *fp;
    fp = fopen("bank.dat" , "rb");
    if(fp == NULL){
        printf(" no account found \n");
        return;
    }
    fread(&b , sizeof(b) , 1 , fp);
    fclose(fp);
    printf("\nAccount number : %d" , b.accno);
    printf("\nName : %s" , b.name);
    printf("\nBalance : %.2f\n" , b.balance);
}
int main(){
    int choice;
    while(1){
        printf("\nBANK MANAGMENT SYSTEM\n");
        printf("1. create account\n");
        printf("2. deposit\n");
        printf("3. withdraw\n");
        printf("4. balance enquiry\n");
        printf("5. exit\n");
        printf(" enter choice :");
        scanf("%d" , &choice);
        switch(choice){
            case 1:
            createAcc();
            break;
            case 2:
            deposit();
            break;
            case 3:
            withdraw();
            break;
            case 4:
            checkbalance();
            break;
            case 5:
            printf(" Thankyou\n");
            break;
            exit(0);
            default:
            printf("invalid choice\n");
        }
    }
    return 0;
}