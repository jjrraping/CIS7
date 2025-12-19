/*
Name:		Justin Raping
Date:       12/18/25
Purpose:    Blackjack
*/

//System Libraries
#include <iostream>	//Input output library
#include <cstdlib>	//Random Function
#include <ctime>	//Time Library
#include <string>	//String Library
#include <iomanip>	//Format Library
#include <fstream>	//File Stream Library
#include <cmath>	//Math Library
#include <vector>   //Vector Library
using namespace std;

//User Libraries

//Global Constants
//Only use Scientific Value like PI, Speed of Light, etc…
//Conversion beween units

//Function Prototypes
void    shfDeck(int [],int);	    //Shuffle Deck
bool    aceSrch(vector<int> &,int &);  //Check if the card is an Ace
int     sumHand(vector<int> &);     //Sum total value of hand
bool    splitOp(int,int,int,int,int &,int &,bool &);	//Option to split hand if possible
void    rounNum(int,int &);			//Round number checker
void    rounNum(int,int,int &);		//Round number checker
int     cntRnd();                //Round counter
void    hitHand(int [],int,vector<int> &,int &,int &);
void    hit2Hnd(int [],int,int &,int &,int &);    //Hit for split option
void    rslt(vector<int>,bool,int,int &,int);   //Display results
void    rslt2(int,int,bool,int,int &,int);   //Display results
void	srtHnd(vector<int>);		//Bubble Sort to sort cards in hand

int main(int agri, char **argc)
{
	//Random Seeds are set for the random number generator
	srand(static_cast<unsigned int>(time(0)));
		
	//Declare Variables
	char			action,	//Hit or stand
					playAg;	//Play again decision
	int				player1,//Value of first card dealt to the player
					player2,//Value of second card dealt to the player
					card1,	//Value of 1st card
					card2,	//Value of 2nd card
					dealer,	//Value of card dealt to dealer
					hseHand,//Total value of dealer's hand
					rndNum,	//Check how much times the player has played
					hand1,	//Value of cards on first hand if split
					hand2,	//Value of cards on second hand if split
					betAmt,	//Amount the player bets on the current hand
					money;	//Total amount of money the player has in dollars
	bool			doubC,	//Check if user doubled down
					splitC;	//Check if user split
	float			diff,	//Difference between the score and average
					sum,	//Sum of all previous scores
					avg;	//Average of all scores
	string			userN,	//Player username to add to scoreboard
					scrName,//String to contain the username and score
					scrNme2,//String to contain the standard deviation of all previous scores
					scrNme3,//String to contain the leaderboard
					rule;	//Card Value Rule
	fstream			scoreB2,//File that contains the standard deviation
					scoreB,	//File that contains the scoreboard
					leadB;	//Leaderboard
    vector<int>     total;	//Value of cards for one hand
    int             aceIndx;//Index where there is an ace

	//Initialize Values
	money=1000;//$1000

	//Main menu
	rule="Ace = 1/11     Royals = 10     Number Cards = 2 through 10";
	cout<<"This program plays Blackjack"<<endl;
	cout<<rule<<endl;

	//Scoreboard
	const int MAXCOL=2;
	const int NUMPLY=50;
	string ldrBrd [NUMPLY][MAXCOL];
	scrName="scoreB.dat";
	scrNme2="scoreB2.dat";
	scrNme3="leadB.dat";
	scoreB.open(scrName,ios::app);
	scoreB2.open(scrNme2,ios::out);
	leadB.open(scrNme3,ios::out);
	cout<<"Please enter a 5 character username"<<endl;
	cin>>userN;
	scoreB<<userN<<"	";

	//Do while to allow player to keep playing as long as they have enough
	//money and agree to play more
	do{
        //Round number
		int numCard = 52;
        rndNum=cntRnd();

		//Create and shuffle a deck of cards
		const int SIZE=52;
		int deck[SIZE];
		shfDeck(deck,SIZE);

		//Amount the player wants to bet
		cout<<"You have $"<<money<<endl;
		cout<<"Input the amount of money you wish to bet"<<endl;
		cin>>betAmt;
		//Check to see if the user has played previous rounds
		rounNum(rndNum,betAmt);
		rounNum(rndNum,money,betAmt);

		//Initialize the value of the dealer's and player's first card
		hseHand=0;
        aceIndx=0;
		hand1=hand2=0;
		splitC=false;
		doubC=false;

		//Deal dealer's card
		dealer=rand()%52;//0-51(The size of the deck)
		//If Dealer draws an Ace, make it 11
		if(deck[dealer]==1){
			hseHand+=11;
			deck[dealer]=0;
			numCard--;
		}
		else{
			hseHand+=deck[dealer];
			deck[dealer]=0;
			numCard--;
		}
		cout<<"The dealer hit a "<<hseHand<<endl;

		//Deal player's first card
		player1=rand()%52;//0-51(The size of the deck)
		//When the draw equals 0, it was already drawn, so draw another card if true
		while(deck[player1]==0){
			player1=rand()%52;
		}
		if(deck[player1]>0){
			card1=deck[player1];
            total.push_back(deck[player1]);
			cout<<"Your first card is a "<<deck[player1]<<endl;
			deck[player1]=0;
			numCard--;
		}
    	//Deal player's second card
		player2=rand()%52;//0-51
		while(deck[player2]==0){
			player2=rand()%52;
		}
		if(deck[player2]>0){
			card2=deck[player2];
			cout<<"Your second card is a "<<deck[player2]<<endl;
            total.push_back(deck[player2]);
            deck[player2]=0;
			numCard--;
		}

		//Check if the card is an Ace or not and let the player choose which value he/she wants
		if(aceSrch(total,aceIndx)){
			cout<<"One of your cards is an Ace. Type Y to keep it 11 or anything else to keep it 1."<<endl;
			cin>>action;
			if (action=='Y'){
				total[aceIndx]=11;
                aceIndx++;
				card1=11;
				cout<<"Your current hand has a total value of "<<sumHand(total)<<endl;
			}
			else{
				total[aceIndx]=1;
                aceIndx++;
				card1=1;
				cout<<"Your current hand has a total value of "<<sumHand(total)<<endl;
			}
		}
		//Check if the card is an Ace or not and let player choose the value
		if(aceSrch(total,aceIndx)){
			cout<<"You currently have "<<sumHand(total)<<endl;
			cout<<"One of your cards is an Ace. Type Y to keep it 11 or anything else to keep it 1."<<endl;
			cin>>action;
			if (action=='Y'){
				total[aceIndx]=11;
                aceIndx++;
				card2=11;
				cout<<"You now have a total of "<<sumHand(total)<<endl;
			}
			else{
				total[aceIndx]=1;
                aceIndx++;
				card2=1;
				cout<<"You now have a total of "<<sumHand(total)<<endl;
			}
		}
		else{
			cout<<"You now have a total of "<<sumHand(total)<<endl;
		}
		//Check if the 2 cards have the same value
		//If so, let the player choose to option to split
		splitOp(card1,card2,betAmt,money,hand1,hand2,splitC);

		//Option to double down if player did not split
		if(splitC==false&&betAmt<=money/2){
			cout<<"Would you like to double down?"<<endl;
			cout<<"Y to double down"<<endl;
			cin>>action;
			if (action=='Y'){
				doubC=true;
			}
			else doubC=false;
		}

		//If user split
		if(splitC==true){
            hit2Hnd(deck,SIZE,hand1,hand2,numCard);
		}
		//If user didn't split
		if(splitC==false){
            hitHand(deck,SIZE,total,aceIndx,numCard);
		}

		//Do while loop to make dealer hit their hand until it is 17 or above
		do{
			//dealer+=(dealer<17)?rand()%11+1:0;
            dealer=rand()%52;//0-51(The size of the deck)
            //If Dealer draws an Ace, make it 11
            while(deck[dealer]==0){
                dealer=rand()%52;
            }
            if(deck[dealer]>0){
                hseHand+=deck[dealer];
                deck[dealer]=0;
            }
		}while(hseHand<17);

		//Show the final values
		cout<<"The dealer has "<<hseHand<<endl;
		if(splitC==false){
			cout<<"You have "<<sumHand(total)<<endl;
			srtHnd(total);
		}
		if(splitC==true)cout<<"You have "<<hand1<<" & "<<hand2<<endl;

		//output possible results for the nonsplit option
		if(splitC==false){
            rslt(total,doubC,betAmt,money,hseHand);
		}
		//Possible Outcomes for 2 Hands
		if(splitC==true){
            rslt2(hand1,hand2,doubC,betAmt,money,hseHand);
		}
		//Clear the current vector
        total.clear();
		//Asks the player if they want to play again and make sure they still have money
		if(money>=1){
			cout<<"Type Y to play again"<<endl;
			cin>>playAg;
		}
		//If no money, game ends
		else{
			cout<<"You no longer have any money. Better Luck Next Time."<<endl;
			cout<<"Input a character to exit"<<endl;
			cin>>playAg;
		}
	}while (playAg=='Y'&&money>=1);

	//Scoreboard score
	cout<<"You left with "<<money<<endl;
	scoreB<<money<<endl;
	scoreB.close();

	//Get the average of all scores
	scoreB.open(scrName,ios::in);
	int lineSkp=2;
	string fileLn;
	//Skip the first 2 lines
	for(int i=1;i<=lineSkp;i++){
		getline(scoreB,fileLn);
	}
	//Get the integers and add to the sum
	string x;
	int y;
	float check2;
	while(scoreB>>x>>y){
		sum+=y;
		check2++;
	}
	//Calculate the average of all the scores
	avg=0.0f;
	avg=sum/check2;
	scoreB.close();

	//Access the file again to obtain each individual score
	scoreB.open(scrName,ios::in);
	int linSkp=2;
	string filLn;
	//Skip the first 2 lines
	for(int i=1;i<=linSkp;i++){
		getline(scoreB,filLn);
	}
	//Sum of each of the scores minus the average squared
	string x2;
	int y2;
	diff=0.0f;
	while(scoreB>>x2>>y2){
		diff+=pow((y2-avg),2);
	}
	//Calculating the variance
	diff=diff/check2-1;
	//Calculating the standard deviation
	float stndDev=pow(diff,.5);
	scoreB.close();
	//Add the standard deviation to scoreboard 2
	scoreB2<<"The standard deviation for the previous scores is "<<fixed<<setprecision(3)<<stndDev<<endl;
	scoreB2.close();

	//Input information from scoreboard to leaderboard
	scoreB.open(scrName,ios::in);
	leadB<<"Blackjack Leaderboard"<<endl;
	leadB<<"______________________________________________________________________________"<<endl;
	int lnSkp=2;
	string flLn;
	//Skip the first 2 lines
	for(int i=1;i<=lnSkp;i++){
		getline(scoreB,flLn);
	}
	//Get the amount of players on the leaderboard
	//Amount of players on the leaderboard
	int plyCnt=0;
	while(scoreB>>ldrBrd[plyCnt][0]>>ldrBrd[plyCnt][1]){
		plyCnt++;
	}
	//Create a new array that contains all the scores from the leaderboard
	//and turns them into ints
	int scr[NUMPLY];
	for(int i=0;i<plyCnt;i++){
		scr[i]=stoi(ldrBrd[i][1]);
	}
	//Selection sort to sort the scores from the scoreboard
	for (int j=0;j<plyCnt-1;j++){
		int maxIndx=j;
		for (int i=j+1;i<plyCnt;i++){
			if(scr[i]>scr[maxIndx]){
				maxIndx=i;
			}
		}
		//Swap the scores from the array containing the scores
		int temp=scr[j];
		scr[j]=scr[maxIndx];
		scr[maxIndx]=temp;
		//swap the usernames in the 2-D Array
		string temp2=ldrBrd[j][0];
		ldrBrd[j][0]=ldrBrd[maxIndx][0];
		ldrBrd[maxIndx][0]=temp2;
		//Swap the scores in the 2-D Array
		string temp3=ldrBrd[j][1];
		ldrBrd[j][1]=ldrBrd[maxIndx][1];
		ldrBrd[maxIndx][1]=temp3;

	}
	//Input the sorted information from the 2-D Array to the leaderboard
	for (int i=0;i<plyCnt;i++){
		leadB<<ldrBrd[i][0]<<"	"<<ldrBrd[i][1]<<endl;
	}
	scoreB.close();
	leadB.close();
	//Exit the program
	return 0;
}

//Bubble sort to sort cards
void srtHnd(vector<int>total){
	bool swap;
	int n=total.size();
	do{
		swap=false;
		for(int i=0;i<n-1;i++){
			if(total[i]>total[i+1]){
				swap=true;
				int temp=total[i];
				total[i]=total[i+1];
				total[i+1]=temp;
			}
		}
		n--;
	}while(swap);
	cout<<"The cards you have, in sorted order, are "<<endl;
	for (int i=0;i<total.size();i++){
		cout<<total[i]<<" ";
	}
	cout<<endl;
}
//Hit for one hand
void hitHand(int deck[],int SIZE,vector<int> &total,int &aceIndx, int &numCard){
    char action;
    int player1;
	int cards = 0;
	int gdCard = 0;
	int amount = 21 - sumHand(total);
		for (int i = 0; i < SIZE; i++) {
			if (deck[i] > 0) {
				cards++;
				if (deck[i] <= amount) {
					gdCard++;
				}
			}
		}

    float winProb = (cards > 0) ? (static_cast<float>(gdCard) / cards) * 100.0f : 0.0f;
	cout<<"You have "<<sumHand(total)<<endl;
	cout << fixed << setprecision(2);
	cout << "The chance to hit a safe card is " << winProb << "%" << endl;
	cout<<"Type H to hit or anything else to stand"<<endl;
	cin>>action;
	//Hit option
	while (action=='H'){
		player1=rand()%52;//0-51
		while(deck[player1]==0){
			player1=rand()%52;
		}
		if(deck[player1]>0){
            total.push_back(deck[player1]);
			cout<<"You hit a "<<deck[player1]<<endl;
			deck[player1]=0;
			numCard--;
		}
		if(aceSrch(total,aceIndx)){
			cout<<"You hit an Ace. Type Y to keep it 11 or anything else to keep it 1."<<endl;
			cin>>action;
			if (action=='Y'){
				total[aceIndx]=11;
                aceIndx++;
				cout<<"Your current hand has a total value of "<<sumHand(total)<<endl;
			}
			else{
				total[aceIndx]=1;
                aceIndx++;
				cout<<"Your current hand has a total value of "<<sumHand(total)<<endl;
			}
		}
		//Print player's current total card value
		cout<<"You have "<<sumHand(total)<<endl;
		cout<<"Type H to hit or anything else to stand"<<endl;
		cin>>action;
	}
}
//Hit for 2 hands
void hit2Hnd(int deck[],int SIZE,int &hand1,int &hand2, int &numCard){
    int draw;
    char action;
	//Allow player to keep hitting with two hands
	//Hit for first hand
	cout<<"You have "<<hand1<<" on one hand"<<endl;
	cout<<"You have "<<hand2<<" on the other hand"<<endl;
	cout<<"Type H to hit for your first hand"<<endl;
	cin>>action;
	while(action=='H'){
		draw=rand()%52;
        while(deck[draw]==0){
            draw=rand()%52;
        }
        if(deck[draw]>0){
            //Ace option
            if(deck[draw]==1){
                cout<<"You hit an ace. Type Y to keep it 11 or anything else to make it 1."<<endl;
                cin>>action;
                if (action=='Y')hand1+=11;
                else hand1+=1;

            }
            else hand1+=deck[draw];
            deck[draw]=0;
			numCard--;
        }
		//Print user's first hand value
		cout<<"You have "<<hand1<<" for your first hand"<<endl;
		cout<<"H to hit. Anything else to stand"<<endl;
		cin>>action;
	}
	//Hit for second hand
	cout<<"You have "<<hand2<<" for your second hand"<<endl;
	cout<<"Type H to hit for your second hand"<<endl;
	cin>>action;
	while(action=='H'){
		draw=rand()%52;
        while(deck[draw]==0){
            draw=rand()%52;
        }
        if(deck[draw]>0){
            //Ace option
            if(deck[draw]==1){
                cout<<"You hit an ace. Type Y to keep it 11 or anything else to make it 1."<<endl;
                cin>>action;
                if (action=='Y')hand2+=11;
                else hand2+=1;
            }
            else hand2+=deck[draw];
            deck[draw]=0;
			numCard--;
        }
		//Print user's first hand value
		cout<<"You have "<<hand2<<" on your second hand"<<endl;
		cout<<"H to hit. Anything else to stand"<<endl;
		cin>>action;
	}
}
//One hand results
void rslt(vector<int> total,bool doubC,int betAmt,int &money,int hseHand){
	//Player Bust
	if(sumHand(total)>21){
		cout<<"You have over 21. You lost."<<endl;
		if(doubC==true){
			money-=betAmt*2;
			cout<<"You now have "<<money<<endl;
		}
		else{
			money-=betAmt;
			cout<<"You now have "<<money<<endl;
		}
	}
	//Dealer Bust
	else if(hseHand>21){
		cout<<"The dealer busted. You won!"<<endl;
		if(doubC==true)money+=betAmt*2;
		else money+=betAmt;
		cout<<"You now have "<<money<<endl;
	}
	//Player Higher Hand
	else if(sumHand(total)>hseHand && sumHand(total)<=21){
		cout<<"You have the higher hand. You won!"<<endl;
		if(doubC==true)money+=betAmt*2;
		else money+=betAmt;
		cout<<"You now have "<<money<<endl;
	}
	//Dealer Higher Hand
	else if(hseHand>sumHand(total) && hseHand<=21){
		cout<<"The dealer has the higher hand. You lost."<<endl;
		if(doubC==true)money-=betAmt*2;
		else money-=betAmt;
		cout<<"You now have "<<money<<endl;			
	}
	//Tie
	else{
		cout<<"The result is a tie"<<endl;
	}
}
//Two hand results
void rslt2(int hand1,int hand2,bool doubC,int betAmt,int &money,int hseHnd){
	//First hand bust
	if(hand1>21){
		cout<<"You have over 21. Your first hand lost."<<endl;
		money-=betAmt;
		cout<<"You now have "<<money<<endl;				
	}
	//Dealer Bust
	else if(hseHnd>21){
		cout<<"The dealer busted. Your first hand won!"<<endl;
		money+=betAmt;
		cout<<"You now have "<<money<<endl;				
	}
	//First hand Higher Value
	else if(hand1>hseHnd && hand1<=21){
		cout<<"You have the higher hand. Your first hand won!"<<endl;
		money+=betAmt;
		cout<<"You now have "<<money<<endl;
	}	
	//Dealer Higher Hand			
	else if(hseHnd>hand1 && hseHnd<=21){
		cout<<"The dealer has the higher hand. You first hand lost."<<endl;
		money-=betAmt;
		cout<<"You now have "<<money<<endl;
	}	
	//Push				
	else cout<<"The result is a tie for your first hand"<<endl;

	//Second hand bust
	if(hand2>21){
		cout<<"You have over 21. Your second hand lost."<<endl;
		money-=betAmt;
		cout<<"You now have "<<money<<endl;
	}	
	//Dealer bust			
	else if(hseHnd>21){
		cout<<"The dealer busted. Your second hand won!"<<endl;
		money+=betAmt;
		cout<<"You now have "<<money<<endl;
	}	
	//Second hand higher value		
	else if(hand2>hseHnd && hand2<=21){
		cout<<"You have the higher hand. Your second hand won!"<<endl;
		money+=betAmt;
		cout<<"You now have "<<money<<endl;
	}	
	//Dealer higher hand			
	else if(hseHnd>hand2 && hseHnd<=21){
		cout<<"The dealer has the higher hand. You lost."<<endl;
		money-=betAmt;
		cout<<"You now have "<<money<<endl;
	}	
	//Push				
	else{
		cout<<"The result is a tie for your second hand"<<endl;
	}
}
//Count the number of games played
int cntRnd(){
    static int check=0;
    check++;
    return check;
}
//Display option for first game
void rounNum(int check,int &betAmt){
	if(check==1){
		while(betAmt<1||betAmt>1000){
			cout<<"Please input an amount between 1-1000"<<endl;
			cin>>betAmt;
		}
	}
}
//Display option for multiple games played
void rounNum(int check,int money,int &betAmt){
	int vldInpt=0;
	if(check>1){
		while(betAmt<1||betAmt>money){
			cout<<"Please input an amount between 1-"<<money<<endl;
			cin>>betAmt;
			vldInpt++;
			if(vldInpt==10)exit(1);
		}			
	}
}
//Option to let player split if requirements are met
bool splitOp(int card1,int card2,int betAmt,int money,int &hand1,int &hand2,bool &splitC){
	char action;
	if(card1-card2==0&&betAmt<=money/2){
		cout<<"You have 2 cards of the same value."<<endl;
		cout<<"Would you like to split? Y to split."<<endl;
		cin>>action;
		if (action=='Y'){
			hand1=card1;
			hand2=card2;
			splitC=true;
            return true;
		}
		else splitC=false;
	}
    return false;
}
//Shuffle deck
void shfDeck(int deck[],int SIZE=52){
	int count=0;
	int aceC=0;
	int twoC=0;
	int thrC=0;
	int fouC=0;
	int fivC=0;
	int sixC=0;
	int sevC=0;
	int eigC=0;
	int ninC=0;
	int tenC=0;
	int card;
	for(int i=0;i<SIZE;i++){
		do{
			card=rand()%10+1;//1-10
		}while((card == 1 && aceC >= 4) ||(card == 2 && twoC >= 4) ||
               (card == 3 && thrC >= 4) ||(card == 4 && fouC >= 4) ||
               (card == 5 && fivC >= 4) ||(card == 6 && sixC >= 4) ||
               (card == 7 && sevC >= 4) ||(card == 8 && eigC >= 4) ||
               (card == 9 && ninC >= 4) ||(card == 10 && tenC >= 16));
		if(card==1){
			deck[i]=1;
			aceC++;
		}
		if(card==2){
			deck[i]=2;
			twoC++;
		}
		if(card==3){
			deck[i]=3;
			thrC++;
		}
		if(card==4){
			deck[i]=4;
			fouC++;
		}
		if(card==5){
			deck[i]=5;
			fivC++;
		}
		if(card==6){
			deck[i]=6;
			sixC++;
		}
		if(card==7){
			deck[i]=7;
			sevC++;
		}
		if(card==8){
			deck[i]=8;
			eigC++;
		}
		if(card==9){
			deck[i]=9;
			ninC++;
		}
		if(card==10){
			deck[i]=10;
			tenC++;
		}
	}
}
//Linear search that looks for aces
bool aceSrch(vector<int> &total,int &aceIndx){
    //static int aceIndx=0;
    for (int i=aceIndx;i<total.size();i++){
        if(total[i]==1){
            aceIndx=i;
            return true;
        }
    }
    return false;
}
//Total value of current hand
int sumHand(vector<int> &total){
    int sum=0;
    for(int i=0;i<total.size();i++){
        sum+=total[i];
    }
    return sum;
}

