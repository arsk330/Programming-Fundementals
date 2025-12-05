#include<iostream>
#include<string>
#include<iomanip>
#include<windows.h>
#include<cstdlib>
#include<fstream>
#include<ctime>
int n1=5;
int n2=5;
int col=1;
char record[10][10];
char record1[10][10];
int shipsize[5]={5,4,3,3,2};
int shipdata[5][3];
int shipdata1[5][3];
char grid[10][10];
char grid1[10][10];
int score1=0;
int score2=0;
bool pl=false;
bool shipsink[5]={false,false,false,false,false};
bool shipsink1[5]={false,false,false,false,false};
using namespace std;
void setRandomShips(char board[10][10]);
void vsComputer(char playerBoard[10][10],char computerBoard[10][10]);
void computerAttack(char playerBoard[10][10],int &computerScore);
bool checkSunkShip(int number, bool isPlayer);
void updateScore(int &score);
void initializeBoard(char board[10][10]);
void clearScreen();
void placeship(char board[10][10],int row,int column,int as);
void playerAttack(char opponentBoard[10][10], int &playerScore);
bool placement(char board[10][10],int size,int ro,int co,int d=1);
int showGameMenu();
void displayResult(int player1Score, int player2Score);
void clearBoard(char board[10][10]);

void printBoard(char board[10][10], bool hideShips=false);
void displayBoard(char board[10][10],char gird[10][10],char se[10][10]);
void updateScore(int &score);
//it displays the result of game
void displayResult(int player1Score, int player2Score)
{
	if(player1Score>player2Score)
	{
		cout<<"Player wins the game "<<endl;
		cout<<"Final Score "<<player1Score<<endl;	
	}else
	{
		if(player1Score<player2Score)
		{
			cout<<"Computer wins the game "<<endl;
			cout<<"Final Score "<<player1Score<<endl;
		}else if(player1Score==player2Score)
		{
			cout<<"Game ends with no winner   "<<endl;
		}
	}
}
//Add the Store when  Hits the ship
void updateScore(int &score)
{
	score+=10;
}
//it is for  the checking the number of ships sunk or not
void check(bool player)
{
	if(player==true)
	{
		for(int i=0;i<5;i++)
		{
			string shipname[5]={"Aircraft Carrier","Battleship","Destroyer","Submarine","Patrol Boat"};
			bool sunk=checkSunkShip(i,player);
			if(sunk==true)
			{
				if(shipsink[i]==false)
				{
					cout<<"Computer has destroyed "<<shipname[i]<<" ship "<<endl;
					shipsink[i]=true;
					n1-=1;
				}
			}
		}
	}else
	{
		for(int i=0;i<5;i++)
		{
			string shipname[5]={" Aircraft Carrier","Battleship","Destroyer","Submarine","Patrol Boat"};
			bool sunk=checkSunkShip(i,player);
			if(sunk==true)
			{
				if(shipsink1[i]==false)
				{
					cout<<"Computer "<<shipname[i]<<" ship has destroyed"<<endl;
					shipsink1[i]=true;
					n2-=1;
				}
			}
		}
		
	}
}
//Player attacks the Opponent leader board and ships
void playerAttack(char opponentBoard[10][10],int &playerScore)
{
    int r, c;
    for(int i = 0; i < n1 + 1; i++)
    {        
        bool valid = false;
        
        while(!valid)
        {
            cout<<"Enter row number for Targeting (0-9): ";
            cin>>r;
            cout<<" Enter column  for Targeting (0-9): ";
            cin>>c;
            if(r<0||r>9||c<0||c>9)
            {
                cout << "Invalid Ship Cell! Try again." << endl;
            }
            else if(opponentBoard[r][c] == 'X' || opponentBoard[r][c] == 'O')
            {
                cout << "Already fired !  Try again." << endl;
            }
            else
            {
                valid = true;
            }
        }        
        if(opponentBoard[r][c] == 'S')
        {
            cout<<"\t\t HIT the Shot !"<<endl;
            updateScore(playerScore);  
        }
        else if(opponentBoard[r][c] =='~')
        {
            cout<<"\t\t MISS! the Shot "<<endl;
            playerScore-=1;  
        }
        placeship(opponentBoard, r, c, 3);
        placeship(grid1, r, c, 3);
        placeship(record1, r, c, 3);
    }
}
//Check whether the ship is sink or not
bool checkSunkShip(int number, bool isPlayer)
{
	int sr,sc,o,sl;
	if(isPlayer==true)
	{
		sr=shipdata[number][0];
		sc=shipdata[number][1];
		o=shipdata[number][2];
		sl=shipsize[number];
	}else
	{
		sr=shipdata1[number][0];
		sc=shipdata1[number][1];
		o=shipdata1[number][2];
		sl=shipsize[number];
	}
	int c=0;
	if(o==0)
	{
		for(int i=0;i<sl;i++)
		{
			int cr=sr;
			int cc=sc+i;
			if(isPlayer==true)
			{
				if(record[cr][cc]=='X')
				{
					c+=1;
				}
			}else
			{
				if(record1[cr][cc]=='X')
				{
					c+=1;
				}
				
			}
		}
	}else
	{
		for(int i=0;i<sl;i++)
		{
			int cr=sr+i;
			int cc=sc;
			if(isPlayer==true)
			{
				if(record[cr][cc]=='X')
				{
					c+=1;
				}
			}else
			{
				if(record1[cr][cc]=='X')
				{
					c+=1;
				}
			}
		}	
	}
	if(c==sl)
	{
		if(isPlayer==true)
		{
			if(o==0)
			{
				for(int i=0;i<sl;i++)
				{
					int cr=sr;
					int cc=sc+i;
					record[cr][cc]='s';
				}
			}else
			{
				for(int i=0;i<sl;i++)
				{
					int cr=sr+i;
					int cc=sc;
					record[cr][cc]='s';
				}
			}
		}else
		{
			if(o==0)
			{
				for(int i=0;i<sl;i++)
				{
					int cr=sr;
					int cc=sc+i;
					record1[cr][cc]='s';
				}
			}else
			{
				for(int i=0;i<sl;i++)
				{
					int cr=sr+i;
					int cc=sc;
					record1[cr][cc]='s';
				}
			}
		}
	return true;	
	}
	return false;
}

//it randomly attacks on PLayer ships
void computerAttack(char playerBoard[10][10],int &computerScore)
{
    int r, c;
    for(int i = 0; i < n2 + 1; i++)
    {
		do
        {
            r = rand() % 10;
            c = rand() % 10;
        } while(playerBoard[r][c] == 'X' || playerBoard[r][c] == 'O');
        pl = true; 
        
        if(playerBoard[r][c] == 'S')
        {
            updateScore(computerScore);
        }
        else if(playerBoard[r][c] == '~')
        {
            computerScore-=1;
        }
        placeship(playerBoard, r, c, 3);
        placeship(grid,r,c,3);
        placeship(record,r,c,3);
    }
    
    pl = false;
}
//for Colourinf the Board
void setColor(int textColor, int bgColor)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), bgColor * 16 + textColor);
}
//Place the Random Ships
void setRandomShips(char board[10][10])
{
	
	int c,r;
	int num=0;
	if(pl==true)
	{
		int l,o;
		for(int i=5;i>=1;i--)
		{
		
			int size=shipsize[num];
			do
			{
				c=rand()%10;
				r=rand()%10;
			}while( placement(board,size,r,c));
			l=r;
			o=c;
			shipdata[num][0]=l;
			shipdata[num][1]=o;
			shipdata[num][2]=0;
			for(int j=0;j<shipsize[num];j++)
			{
				placeship(board,r,c,15);
				placeship(record,r,c,15);
				c++;
			}
			num++;
		}
	}else if(pl==false)
	{
		int l,o;
		for(int i=5;i>=1;i--)
		{
			
			int size=shipsize[num];
			do
			{
				c=rand()%10;
				r=rand()%10;
			}while(r<0||r>9||(c + size -1 >9 )||c>9||c<0 || placement(board,size,r,c));
			l=r;
			o=c;
			shipdata1[num][0]=l;
			shipdata1[num][1]=o;
			shipdata1[num][2]=0;
			for(int j=0;j<shipsize[num];j++)
			{
				placeship(board,r,c,15);
				c++;
			}
			num++;
		}	
	}	
}
// It Displays the enemy board and ours board and display which ship is sunk
void displayBoard(char board[10][10],char gird[10][10],char se[10][10])
{
	cout<<endl<<"\t  Enemy board";
	cout<<"\t\t\t\t\tOpponent View";
	cout<<"\t\t\t\t\t    Your board"<<endl<<endl;
	cout<<"    ";
	for(int i=0;i<10;i++)
	{
		cout<<i<<" ";
	}
	cout<<"\t       ";
	cout << "0     1     2     3     4     5     6     7     8     9  ";
	cout<<"\t    ";
	for(int i=0;i<10;i++)
	{
		cout<<i<<" ";
	}
	cout<<endl;
	for(int i=0;i<10;i++)
    	{
    		cout<<" "<<i <<"  ";
    		for(int m=0;m<10;m++)
    		{
    			cout<<board[i][m]<<" ";
			}
    		cout<<"\t "<<i <<"  ¦";
  	  		for(int j=0;j<10;j++)
    		{
    			if(se[i][j]=='X')
    			{
    				setColor(7, 4); cout << "  X  "; setColor(7,0);cout<<"¦";
				}else if(se[i][j]=='O')
				{
					setColor(7, 10); cout << "  O  "; setColor(7,0);cout<<"¦";
				} else if(se[i][j]=='s')
				{
					setColor(7, 13); cout << "  S  "; setColor(7,0);cout<<"¦";
				}else
				{
					setColor(7, col); cout <<"  "<<se[i][j]<<"  " ; setColor(7,0);cout<<"¦";
				}
			}
			
			cout<<"\t "<<i <<"  ";
    		for(int m=0;m<10;m++)
    		{
    			cout<<gird[i][m]<<" ";
			}
			cout<<endl;
			cout<<"\t\t\t\t "<< "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+"<<endl;
		}
}
//Initalize the board 
void initializeBoard(char board[10][10])
{
	for(int i=0;i<10;i++)
	{
		for(int j=0;j<10;j++)
		{
			board[i][j]='~';
			record[i][j]='~';
			record1[i][j]='~';
			grid[i][j]='.';
			grid1[i][j]='.';
		}
	}	
}
//Place the Ship and Target cell 
void placeship(char board[10][10],int row,int column,int as)
{
	if(pl==true)
	{
		if(as==15)
		{
			board[row][column]='S';
		}else if(as==40)
		{
			board[row][column]='~';
		}else if(as==3)
		{
			if(board[row][column]=='S')
			{
				board[row][column]='X';
				record[row][column]='X';
				grid[row][column]='X';
			}else	if(board[row][column]=='~') 
			{
			    board[row][column]='O';	
			    record[row][column]='O';
				grid[row][column]='O';	
			}
		}	
	}else if(pl==false)
	{
		if(as==15)
		{
			board[row][column]='S';
		}else if(as==40)
		{
			board[row][column]='~';
		}else if(as==3)
		{
			if(board[row][column]=='S')
			{
				board[row][column]='X';
				record1[row][column]='X';
				grid1[row][column]='X';
			}else	if(board[row][column]=='~') 
			{
			    board[row][column]='O';	
			    record1[row][column]='O';
				grid1[row][column]='O';	
			}
		}	
	}
}
//Check whether ship is placed or not in that choose cell  keep in mind of Ship size
bool placement(char board[10][10],int size,int ro,int co,int d)
{ 
	if(d==1) 
	{
		for(int j=0;j<size;j++)
		{
			if(board[ro][co]=='S')
			{
			return true;
		}
		co++;	
	}
	}
	if(d==2)
	{
		
		if(board[ro][co]=='X'||board[ro][co]=='O')
		{
		return true;
		}
			
	}
	
	return false;
}
//it Rotate the Ship
bool vertical(char board[10][10], int sizee, int ro, int co)
{
    for (int j=0;j<sizee;j++)
    {
        if (board[ro + j][co] == 'S') 
		{
			return true;	
		}
    }
    return false;
}
//The Game  functions works here
void p2()
{
	string shipname[5]={"Aircraft Carrier","Battleship","Destroyer","Submarine","Patrol Boat"};
	char game[10][10];
	char game1[10][10];
	initializeBoard(game);
	initializeBoard(game1);
	srand(time(0));
	int q=0,place,r,c,k,option;
	int num=0;
	string name;                                                                                
	cout<<"Enter your Name : ";
	cin>>name;
	printBoard(game);
	q=0;
	do
	{
	if(q>0)
	{
		cout<<"Invalid ";
	}		
		cout<<"Ship placement option : ";
		cout<<"1. Manually   ";
		cout<<"2. Randomly    ";
		cin>>place;
		q++;		
	}while(place>2||place<=0);
	if (place==1)
	{
		for(int i=5;i>=1;i--)
		{
			int c1=0,c2=0,c3=0;
			int r1=0,r22=0,l=0,o=0;
			q=0;
			int size=shipsize[num];
			cout<<shipname[num]<<" has "<<shipsize[num]<<" size"<<endl;
			do
			{
				if(q>0)
				{
					cout<<"Invalid option Again ";
				}
				k=0;
				do
				{
					if(k>0)
					{
						cout<<"Invalid option Again ";
					}
					cout<<"Enter the number of column (0-9) : ";
					cin>>c;
					k++;
			}while(c>9||c<0);
			cout<<"Enter the number of rows (0-9) : ";
			cin>>r;
			q++;
			}while(r<0||r>9||(c + size -1 >9 )||c>9||c<0 || placement(game,size,r,c));
			int roo=r;
			 c1=c;
			 c2=c;
			 c3=c;
			 r1=r;
			 r22=r;
			l=r;
			o=c;
			for(int j=0;j<shipsize[num];j++)
			{
				placeship(game,r,c,15);
				c++;
			}			
			printBoard(game);
			char ch;
			cout<<"Do you want to rotate the ship (Y or N ) : ";
			cin>>ch;
			int a=0;
			if(ch=='Y'||ch=='y')
			{
				
				if(vertical(game,size,roo,c1)==false && (roo+size-1)<=9)
				{
					a=10;
					shipdata[num][2]=1;
				}else 
				{
					a=2;
					cout<<"It cannot rotate vertically"<<endl;
					shipdata[num][2]=0;
				}
					shipdata[num][0]=l;
					shipdata[num][1]=o;
			}else if (ch=='N'||ch=='n')
			{
				cout<<"OK! you do not want to rotate"<<endl;
				shipdata[num][2]=0;
			}else if(ch<='Z'&&ch>='A'||ch<='z'&&ch>='a')
			{
				cout<<"Invalid Input "<<endl;
			}
			if(a==10)
			{
				for(int j=0;j<shipsize[num];j++)
			    {
			    	a=40;
					placeship(game,r1,c2,a);
					c2++;
				}				
				for(int j=0;j<shipsize[num];j++)
				{
					a=15;
					placeship(game,r22,c3,a);
					r22++;
				}
				printBoard(game);
			}
			num++;
	    }	    
	}else if(place==2)
	{
		num=0;
		for(int j=5;j>=1;j--)
		{
			cout<<shipname[num]<<" has "<<shipsize[num]<<" size"<<endl;
			num++;
		}
		pl=true;
		setRandomShips(game);
		pl=false;		
	}
	cout<<"Now Computer Ship Placed "<<endl;
	setRandomShips(game1);
	cout<<"\nComputer has placed all ships secretly!"<<endl;
	cout<<"Let's start the battle!\n"<<endl;
	bool over=false;
	while(!over)
	{
		if(n2==0)
		{
			clearScreen();
			cout<<"Congratulation ! You won the Battle "<<endl;
			cout<<name<<" Destroyed all the ships"<<endl;
			displayResult(score1,score2);
			ofstream file("leader.txt",ios::app);
			if(file.is_open())
			{
				if(score1>score2)
				{
					file<<name<<" "<<" Wins "<<" "<<score1<<endl;
					
				}
				file.close();
				cout<<"Winnig person with score is stored"<<endl;	
			}
			over=true;
			break;			
		}
		if(n1==0)
		{
			clearScreen();
			cout<<"Congratulation ! Computer won the Battle "<<endl;
			cout<<"Computer destroyed all the ships"<<endl;
			ofstream file("leader.txt",ios::app);
			if(file.is_open())
			{
				
				if(score1<score2)
				{
					file<<" Computer" <<"  Wins "<<" "<<score2<<endl;
					
				}else if(score1==score2)
				{
					file<<" Match with draw"<<endl;	
				}
				file.close();
				cout<<"Winnig person with score is stored"<<endl;	
			}else
			{
				cout<<"No File created"<<endl;
			}
			over=true;
			displayResult(score1,score2);			
			over=true;
			break;			
		}
		clearScreen();
		displayBoard(grid1,grid,record1);
		cout<<"Player have "<<n1+1<<" Shots "<<endl;
		cout<<"Player Score "<<score1<<endl;
		cout<<"Computer Score "<<score2<<endl;
		playerAttack(game1,score1);
		check(false);
		clearScreen();
		computerAttack(game,score2);
		check(true);
	}	
}
//It displays the menu of the game
int showGameMenu()
{
	int number,option;
	cout<<" ======================================"<<endl;
	cout<<endl<<" \tWELCOME TO BATTLESHIP GAME "<<endl<<endl;
	cout<<" ======================================"<<endl<<endl;
	cout<<" \t       MAIN MENU  "<<endl<<endl;
	cout<<" --------------------------------------"<<endl;
	cout<<" 1. Start New Game "<<endl;
	cout<<" 2. Instructions "<<endl;
	cout<<" 3. View Leaderboard "<<endl;
	cout<<" 4. Exit "<<endl;
	cout<<" --------------------------------------"<<endl<<endl;
	srand(time(0));
	cin>>number;
	if(number==1)
	{   
		cout<<"Choose the modes "<<endl;        
		cout<<"1. Player Vs Player "<<endl;
		cout<<"2. Player Vs Computer "<<endl;
		cin>>option;
		int e,b=0;
		do{
			if(b>0)
			{
				cout<<"Select Only valid input ";
			}
			cout<<"Choose the colour of Battleship "<<endl;
			cout<<"1.Blue "<<endl;
			cout<<"2.Green "<<endl;
			cout<<"3.Magneta "<<endl;
			cin>>e;
			b++;
		}while(e<=0||e>3);
		if(e==1)
		{
			col=1;
		}else if(e==2)
		{
			col=2;
		}else if(e==3)
		{
			col=5;
		}
		
		if(option==2)
		{
			clearScreen();
			p2();	
		}
	}else if(number==2)
	{
		clearScreen();
		cout<<"-----------------------------------------"<<endl;
		cout<<"\t\tINSTRUCTIONS "<<endl<<endl;
		cout<<"-----------------------------------------"<<endl<<endl;
		cout<<"   1. Place your ships on the board."<<endl;
		cout<<"   2. You and Computer/Player 2 take turns firing shots."<<endl;
		cout<<"   3. 'O' means MISS, 'X' means HIT."<<endl;
		cout<<"   4. Sink all enenmy ships to win!"<<endl;
		cout<<"   5. Your score is based on accuracy and speed."<<endl;
		cout<<"-----------------------------------------"<<endl<<endl;
	}else if(number==3)
	{
		clearScreen();
		cout<<endl;
		cout<<"-----------------------------------------\n";
		cout<<"              LEADERBOARD                \n";
		cout<<"-----------------------------------------"<<endl;
		string sd;
		ifstream file("leader.txt");
		for(;getline(file,sd);)
		{
			cout<<sd<<endl;
		}
		file.close();
		
		
	}else if(number==4)
	{
		return 0;
	}else
	{
		cout<<"Invalid number "<<endl;
	}
	
	return 0;
	
}
//It Prints the Board after every PLacing ship manually and also at start
void printBoard(char board[10][10], bool hideShips)
{
	cout<<endl;
    cout << "       0     1     2     3     4     5     6     7     8     9  " << endl;

    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    if(hideShips==false)
    {
    	for(int i=0;i<10;i++)
    	{
    		cout<<" "<<i <<"  ¦";
  	  		for(int j=0;j<10;j++)
    		{
    			if(board[i][j]=='X')
    			{
    				setColor(7, 4); cout << "  X  "; setColor(7,0);cout<<"¦";
				}else if(board[i][j]=='O')
				{
					setColor(7, 13); cout << "  O  "; setColor(7,0);cout<<"¦";
				} else if(board[i][j]=='S')
				{
					setColor(0,15);cout<<"  "<<board[i][j]<<"  " ;setColor(7,0);cout<<"¦";
				}else
				{
					setColor(7, col); cout <<"  "<<board[i][j]<<"  " ; setColor(7,0);cout<<"¦";
				}
			}
			cout<<endl;
			cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
		}
	}else if(hideShips==true)
    {
    	for(int i=0;i<10;i++)
    	{
    		cout<<" "<<i <<"  ¦";
  	  		for(int j=0;j<10;j++)
    		{
    			if(board[i][j]=='X')
    			{
    				setColor(7, 4); cout << "  X  "; setColor(7,0);cout<<"¦";
				}else if(board[i][j]=='O')
				{
					setColor(7, 13); cout << "  O  "; setColor(7,0);cout<<"¦";
				}else
				{
					setColor(7, col); cout <<"  "<<board[i][j]<<"  " ; setColor(7,0);cout<<"¦";
				}
			}
			cout<<endl;
			cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
		}
			
	}
}
//It Clears the Screen
void clearScreen()
{
	system("CLS");
}
int main()
{
	showGameMenu ();	
	return 0;
}