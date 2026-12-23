#include<stdio.h>
#include<string.h>
#define MAX 100
#define ID 32
#define NAME 100
void trim(char str[])
{
 size_t len = strlen(str);
 if(len>0 && str[len - 1] == '\n')
 {
  str[len - 1] = '\0';
 }
}
void clr_ip_buff()
{
 int ch;
 while((ch = getchar()) != '\n' && ch != EOF);
}
double cpt_echarge(double units)
{
 if(units <= 100.0)
  return units*3.50;
 else if(units <= 200.0)
  return (100.0*3.50)+(units-100.0)*5.00;
 else if(units <= 300.0)
  return (100.0*3.50)+(100.0*5.00)+(units-200.0)*7.25;
 else
  return (100.0*3.50)+(100.0*5.00)+(100.0*7.25)+(units-300.0)*9.00;
}
void receipt(char id[], char name[], double units, double energy, double fcharge, double scharge, double total)
{
 printf("\n==============RECEIPT==============\n");
 printf("\nCustomer ID : %s\n",id);
 printf("\nCustomer Name : %s\n",name);
 printf("\nUnits used : %.2f\n",units);
 printf("\nEnergy Charge : %.2f\n",energy);
 printf("\nFixed Charge : %.2f\n",fcharge);
 printf("\nSurcharge : %.2f\n",scharge);
 printf("\nTotal Bill : %.2f\n",total);
 printf("\n====================================\n");
}
int main()
{
 char ctmid[MAX][ID];
 char ctmname[MAX][NAME];
 double units_used[MAX];
 double echarge[MAX];
 double scharge[MAX];
 double total[MAX];
 double fcharge = 75.00;
 int cnt = 0;
 do {
  printf("How many bills to enter (1-%d)?",MAX);
  if (scanf("%d",&cnt) != 1)
  {
   printf("Please enter a valid number.\n");
   clr_ip_buff();
   cnt = 0;
  } 
 }
 while (cnt < 1 || cnt > MAX);
 clr_ip_buff();
 for(int i=0; i<cnt; i++)
 {
  printf("\n---RECORD %d---\n", i+1);
  printf("Customer ID : \n");
  scanf("%31s",&ctmid);
  trim(ctmid[i]);
  printf("Customer Name : \n");
  scanf("%99s",&ctmname);
  fgets(ctmname[i], NAME, stdin);
  trim(ctmname[i]);
  do {
   printf("Total units used : ");
   if (scanf("%lf",&units_used[i]) != 1)
   {
    printf("Invalid number! Try Again.\n");
    clr_ip_buff();
    units_used[i] = -1.0;
   }
   else if (units_used[i] < 0.0)
   {
    printf("Units cannot be negative.\n");
   }
  }
  while(units_used[i] < 0.0);
  clr_ip_buff();
  echarge[i] = cpt_echarge(units_used[i]);
  if(units_used[i] > 500.0)
  {
   scharge[i] = echarge[i]*0.05;
  }
  else
  {
   scharge[i] = 0.0;
  }
  total[i] = echarge[i] + fcharge + scharge[i];
 }
 for(int i =0; i< cnt; i++)
 {
  receipt(ctmid[i], ctmname[i], units_used[i], echarge[i], fcharge, scharge[i], total[i]);
 }
 return 0;
}
