#include<iostream>
#include<conio.h>
#include<fstream>
#include<windows.h>
#include<typeinfo>
#include<ctime>
#include<string.h>


using namespace std;
void welcome();
void Ready();
bool Start();
void SelectCareer();
void Name();
void win();
void Fight();
void Boss();
void lose();

int HP,DP,LV=1,Dplus;
int num_quest=0;
string code;
char name[30];
int HP_boss,DP_boss,DEF_boss;

struct
	{
		string q;
		string ch1;
		string ch2;
		string ch3;
		string ch4;
		string ans;
	}quest[10000];
	
	
int main()
{
	playagain:
	welcome();
	Ready();
	Name();
	Boss();
	Sleep(2000);
	SelectCareer();
	
	char pop;
	if(!Start())
		cout << "\n\t\t\t\t\tYou LOSE!!!, The ZOMBIE BOSS killed you\n\n";
		
	else
		cout << "\n\t\t\t\t\tYou WIN!!!, The ZOMBIE BOSS is killed\n\n";
	f:	
	cout << "\t\t\t\tDo you want to play again???? (Y/N): ";
	pop = getche();
	if(pop == 'y'||pop == 'Y')
	{
		
		cout << "\n\t\t\t-----------------------------------------------------------------------------\n\n";
		goto playagain;
		
	}
		
	else if(pop == 'n'|| pop=='N')
	{
		cout << "\n\t\t\t-----------------------------------------------------------------------------\n";
		cout << "\n\n\n\t\t\t\t\t   !!!!!!!!!GOOD BYE!!!!!!!!!\n\n\n";
	}
	else
	{
		cout << "\n\t\t\t\t\t\t\tInvalid Input\n";
		cout << "\n\t\t\t-----------------------------------------------------------------------------\n\n";
		goto f;
	}
		
}


void Name()
{
	cout << "\t\t\t\t\tEnter your name: ";
	cin.get(name,30);
	cout << "\n\t\t\t\t\tHello!!! "<< name<<endl<<endl;
}
void welcome()
{
	int cnt=1;
	cout << "\n\n					Welcome to SAMSEN VS Zombie Edition\n";
	cout << "\n			    	  (You should play this game in PC Full screen)";
	cout << "\n					   	   Are you ready????\n";
	i:
	cout << "\n					      Press Y/N for \"Yes\" or \"No\" ";
	
	do{
		
		cout << "\n\n               					   Your answer is : ";
		char a;
		a = getche();
		if(a == 'Y'||a=='y')
			break;
		else if(a=='N'||a=='n')
		{
				
				if(cnt<2)
				{
					cout << "\n\t\t\t\t\t -------------------------------------------\n\n\t\t\t\t\t      Why do you enter this game???\n\t\t\t\t\t\t   What do you want???";
					cout << "\n\n						  !!!Let's try again!!!\n";
					cout << "\n					-------------------------------------------";
					fflush(stdin);
					cnt++;	
					goto i;
				}
					
				else 
				{
					cout << "\n\n\t\t\t\t\t\tOK!! I judge you are ready!!!\n";
					break;
				}
		}
		else
		{
			cout << "\n\n					-------------------------------------------\n\n\t\t\t\t\t\tWhat is your answer???\n\n\t\t\t\t\t\tDid you read this message\n";
			cout << "\t\t\t\t\t!!!!! Press Y/N for \"Yes\" or \"No\"!!!!!";
		}
	}while(true);
}

void Ready()
{
	cout << "\n\n\t\t\t\t\t-------------------------------------------";
	cout << "\n\n\t\t\t\t\t\t       Downloading";
	for(int i=0;i<3;i++)
	{
		Sleep(500);
		cout << "\n\t\t\t\t\t\t\t   .";
	}
	ifstream FileQuest("Question.txt");
	
	while(!FileQuest.eof())
	{
		getline(FileQuest,quest[num_quest].q);
		getline(FileQuest,quest[num_quest].ch1);
		getline(FileQuest,quest[num_quest].ch2);
		getline(FileQuest,quest[num_quest].ch3);
		getline(FileQuest,quest[num_quest].ch4);
		getline(FileQuest,quest[num_quest].ans);
		
//		cout << endl << quest[num_quest].q <<endl;
//		cout << endl << quest[num_quest].ch1 <<endl;
//		cout << endl << quest[num_quest].ch2 <<endl;
//		cout << endl << quest[num_quest].ch3 <<endl;
//		cout << endl << quest[num_quest].ch4 <<endl;
//		cout << endl << quest[num_quest].ans <<endl;
//		cout << "-----------------------------------------\n";
		num_quest++;
	}
	Sleep(1000);
	cout << "\n\n\t\t\t\t\t\t      Successfully ";
	Sleep(500);
	cout << "\n\n\t\t\t-----------------------------------------------------------------------------\n\n\n";
}

bool Start()
{
	
	for(int i=0;i<num_quest;i++)
	{
		cout << "\t\t\t-------------------------------------------------------------------------------\n";
		string ans;
		cout << "\t\t\tName: " << name;
		cout << "\n\t\t\tCareer: " << code;
		cout << "\n\t\t\tHP: " << HP;
		cout << "\n\t\t\tDP: " << DP;
		cout << "\n\t\t\tLEVEL: " << LV <<"\n\n";
		
		cout << "\t\t\t\tQ:"<< quest[i].q<<"\n\n";
		cout << "\t\t\t\t " << quest[i].ch1 << endl;
		cout << "\t\t\t\t " << quest[i].ch2 << endl;
		cout << "\t\t\t\t " << quest[i].ch3 << endl;
		cout << "\t\t\t\t " << quest[i].ch4 << endl;
		re:
			cout << "\t\t\t\tYour answer: " ;
			cin >> ans;
			if(ans.compare(quest[i].ans)==0)
			{
				cout << "\t\t\t-------------------------------------------------------------------------------\n";
				cout << "\t\t\t\t\t\t\tCorrect\n";
				win();
				Fight();
				cout << "\n\t\t\t\tYou attack Boss, The Boss\'s HP is decrease by "<< DP-DEF_boss-Dplus << endl;
				if(HP_boss <=0)
					return true;
			}
				
			else
			{
				cout << "\t\t\t-------------------------------------------------------------------------------\n";
				cout << "\t\t\t\t\t\t\tIncorrect\n";
				lose();
				Fight();
				cout << "\n\t\t\t\tYou have taken "<< DP_boss << "damages, You have "<< HP << " hearts left\n\t\t\t\tDecrease DP by 20, You have DP "<<DP<< endl;
				if(HP <= 0)
				{
					cout << "\n\n\t\t\t\tGame Over\n";
					return false;
				}
					
			}
			Sleep(4000);
		LV++;
	}
	cout << "\t\t\t\tYou have tried you best BUT zombie boss is too strong\n";
	return false;
}

void SelectCareer()
{
	Sleep(1000);
	cout << "\n\n\t\t\t-----------------------------------------------------------------------------\n\n";
	char ans;
	cout << "\t\t\tMeaning"<<endl;
	cout << "\t\t\t\tHP = Health Point"<<endl;
	cout << "\t\t\t\tDP = Damage Power"<<endl;
	cout << "\t\t\t\tDamage Increase = Increase damage when answering one question correctly"<<endl<<endl;
	Sleep(3000);
	cout << "\t\t\tState of Career"<<endl;
	
//Knife man
	cout << "\t\t\t\tKnife man :\tHP = 100"<<endl;
	cout << "\t\t\t\t\t\tDP = 20"<<endl;
	cout << "\t\t\t\t\t\tcode = \"Knife man\""<<endl;
	cout << "\t\t\t\t\t\tDamage Increase = 50"<<endl<<endl;
//Soldier
	cout << "\t\t\t\tSoldier :\tHP = 80"<<endl;
	cout << "\t\t\t\t\t\tDP = 35"<<endl;
	cout << "\t\t\t\t\t\tcode = \"Soldier\""<<endl;
	cout << "\t\t\t\t\t\tDamage Increase = 30"<<endl<<endl;
//Bomber
	cout << "\t\t\t\tBomber :\tHP = 70"<<endl;
	cout << "\t\t\t\t\t\tDP = 45"<<endl;
	cout << "\t\t\t\t\t\tcode = \"Bomber\""<<endl;
	cout << "\t\t\t\t\t\tDamage Increase = 25"<<endl<<endl;	
//Normal Human
	cout << "\t\t\t\tNormal Human :\tHP = 90"<<endl;
	cout << "\t\t\t\t\t\tDP = 30"<<endl;
	cout << "\t\t\t\t\t\tcode = \"Normal Human\""<<endl;
	cout << "\t\t\t\t\t\tDamage Increase = 35"<<endl<<endl;						
	cout << "\n\t\t\t-----------------------------------------------------------------------------\n\n";
	Sleep(2000);
	i:
	cout << "\t\t\t\t\tOK!!! " << name;
	cout << "\n\t\t\t\t\tChoose your Career\n\n";
	cout << "\t\t\t\t\t1.Knife man\n";
	cout << "\t\t\t\t\t2.Soldier\n";
	cout << "\t\t\t\t\t3.Bomber\n";
	cout << "\t\t\t\t\t4.Normal Human\n";
	cout << "\t\t\t\t\tSelect: ";
	ans = getche();
	
	
		switch(ans)
		{
			case '1':	HP = 100;
					DP = 20;
					code = "Knife man";
					Dplus = 50;
					break;
			case '2':	HP = 80;
					DP = 35;
					code = "Soldier";
					Dplus = 30;
					break;
			case '3':	HP = 70;
					DP = 45;
					code = "Bomber";
					Dplus = 25;
					break;
			case '4':	HP = 90;
					DP = 30;
					code = "Normal Human";
					Dplus = 35;
					break;
			default: cout << "\n\t\t\t\tNo Career, Please choose 1-4 again";
					cout << "\n\n\t\t\t-----------------------------------------------------------------------------\n\n";
					goto i;
		}
	cout << "\n\t\t\t\t\tYour career is " << "\""<< code << "\"\n";
	Sleep(1000);
}

void Boss()
{
	srand(time(NULL));
	HP_boss = (num_quest*3)+300+ (rand()%(500-300+1));
	srand(time(NULL));
	DP_boss = (num_quest*3)+30+ (rand()%(50-30+1));
	srand(time(NULL));
	DEF_boss = (num_quest*0.3)+1 + (rand()%(8-1+1));
	cout << "\t\t\t-------------------------------------------------------------------------------\n";	
	Sleep(1000);
	cout << "\n\t\t\t\t\t\tStatus \"ZOMBIE BOSS\"\n\n";
	cout << "\t\t\t\t\t\tBoss_HP: " << HP_boss << endl;
	cout << "\t\t\t\t\t\tBoss_DP: " << DP_boss << endl;
	cout << "\t\t\t\t\t\tBoss_DEF: " << DEF_boss << endl;
}

void win()
{
	
	HP_boss-=(DP-DEF_boss);
	DP += Dplus;
}

void lose()
{
	HP -= DP_boss;
	DP -= 10;
}

void Fight()
{
	cout << "\t\t\t-----------------------------------------------------------------------------\n\n";
	cout << "\t\t\t\t\t   !!!!!!!!!!!!!!!FIGHT!!!!!!!!!!!!!!!";
	//cout << "\n\n\t\t\t-----------------------------------------------------------------------------\n\n";
	cout << "\n\n\t\t\t\t\t\tStatus \"BOSS\"\n";
	cout << "\t\t\t\t\t\tBoss_HP: " << HP_boss << endl;
	cout << "\t\t\t\t\t\tBoss_DP: " << DP_boss << endl;
	cout << "\t\t\t\t\t\tBoss_DEF: " << DEF_boss << endl <<endl;
}
