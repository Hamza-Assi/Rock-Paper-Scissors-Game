#include<iostream>
#include<cmath>
#include<cstdlib>
#include<ctime>

using namespace std;

enum enGameChoices { Rock = 1, Paper, Scissor };
enum enWinner { Player1 = 1, Computer, Draw };

struct StRoundInfo
{
	short RoundNumber = 0;

	enGameChoices Player1Choise = enGameChoices::Rock;
	enGameChoices ComputerChoise = enGameChoices::Rock;

	enWinner Winner = enWinner::Player1;

	string WinnerName = "";
};

struct StGameResult
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner = enWinner::Player1;
	string WinnerName = "";
};

enGameChoices ReadPlayer1Choise()
{
	short Choise = 1;
	do
	{
		cout << "\nYour Choise : [1]Rock, [2]Paper, [3]Scissor ? ";
		cin >> Choise;
	} while (Choise < 1 || Choise>3);
	return enGameChoices(Choise);
}

short RandomNumbers(int From, int To)
{
	short Random = 0;
	Random = rand() % (To - From + 1) + From;
	return Random;
}

enGameChoices GetComputerChoise()
{
	return enGameChoices(RandomNumbers(1, 3));
}

enWinner WhoWonTheRound(StRoundInfo RoundInfo)
{
	if (RoundInfo.Player1Choise == RoundInfo.ComputerChoise)
	{
		return enWinner::Draw;		//if Player Choise == Computer Choise return Draw.
	}

	switch (RoundInfo.Player1Choise)
	{
	case enGameChoices::Rock:
		if (RoundInfo.ComputerChoise == enGameChoices::Paper)
		{
			return enWinner::Computer;		//Player Choise Rock ,Computer Choise Paper ==>Winner Computer.
		}
		break;
	case enGameChoices::Paper:
		if (RoundInfo.ComputerChoise == enGameChoices::Scissor)
		{
			return enWinner::Computer;			//Player choise Paper ,Computer Choise Scissor ==>winner Computer.
		}
		break;
	case enGameChoices::Scissor:
		if (RoundInfo.ComputerChoise == enGameChoices::Rock)
		{
			return enWinner::Computer;			//Player Choise Scissor ,Computer Choise Rock  ===>winner Computer
		}
		break;

	}
	return enWinner::Player1;					//else ==>Winner Player

}

enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes)
{
	if (Player1WinTimes > ComputerWinTimes)
	{
		return enWinner::Player1;
	}
	else if (ComputerWinTimes > Player1WinTimes)
	{
		return enWinner::Computer;
	}
	else
		return enWinner::Draw;
}

string WinnerName(enWinner Winner)
{
	string ArrOfWinner[3] = { "Player1","Computer","No Winner" };
	return ArrOfWinner[Winner - 1];
}

StGameResult FillGameResult(short GameRound, short Player1WinTimes, short ComputerWinTimes, short DrowTimes)
{
	StGameResult GameResult;
	GameResult.GameRounds = GameRound;
	GameResult.Player1WinTimes = Player1WinTimes;
	GameResult.ComputerWinTimes = ComputerWinTimes;
	GameResult.DrawTimes = DrowTimes;
	GameResult.GameWinner = WhoWonTheGame(Player1WinTimes, ComputerWinTimes);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);

	return GameResult;
}

string ChoiceName(enGameChoices Choice)
{
	string ArrOfChoises[3] = { "Rock","Paper","Scissor" };
	return ArrOfChoises[Choice - 1];
}

void PrintRoundResult(StRoundInfo RoundInfo)
{
	cout << "\n____________Round [" << RoundInfo.RoundNumber << "] _______________\n\n";
	cout << "Player1 Choice: " << ChoiceName(RoundInfo.Player1Choise) << endl;		//ChoiceName==>Fun To return Choice 
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoise) << endl;	//From enum Type To String Type;
	cout << "Round Winner: [" << RoundInfo.WinnerName << "] \n";
	cout << "_____________________________________\n" << endl;

}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2f");
		break;
	case enWinner::Computer:
		system("color 4f");
		cout << "\a";
		break;
	default:
		system("color 6f");
	}
}


StGameResult PlayGame(short HowManyRounds)
{
	StRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins :\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choise = ReadPlayer1Choise();
		RoundInfo.ComputerChoise = GetComputerChoise();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		SetWinnerScreenColor(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Computer)
		{
			ComputerWinTimes++;
		}
		else if (RoundInfo.Winner == enWinner::Player1)
		{
			Player1WinTimes++;
		}
		else
			DrawTimes++;

		PrintRoundResult(RoundInfo);
	}

	return FillGameResult(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);
}

string Tabs(short NumberOfTabs)
{
	string t = "";
	for (int i = 1; i < NumberOfTabs; i++)
	{
		t += "\t";
		cout << t;
	}
	return t;
}

short ReadHowManyRounds()
{
	short NumberOfRounds = 0;
	cout << "How Many Rounds you want To play ?";
	cin >> NumberOfRounds;
	return NumberOfRounds;
}

void ShowGameOverScreen()
{
	cout << Tabs(2) << "____________________________________________________________\n\n";
	cout << Tabs(2) << "	       +++ G A M E  O V E R +++\n";
	cout << Tabs(2) << "____________________________________________________________\n\n";
}


void ShowFinalGameResult(StGameResult GameResult)
{
	cout << Tabs(2) << "________________________[ Game Result ]_____________________\n\n";
	cout << Tabs(2) << "Game Rounds		:" << GameResult.GameRounds << endl;
	cout << Tabs(2) << "Player1 Win Times	:" << GameResult.Player1WinTimes << endl;
	cout << Tabs(2) << "Computer Win Times	:" << GameResult.ComputerWinTimes << endl;
	cout << Tabs(2) << "Drow Times		:" << GameResult.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner		:" << GameResult.WinnerName << endl;
	cout << Tabs(2) << "____________________________________________________________\n\n";

	SetWinnerScreenColor(GameResult.GameWinner);
}

void ResetScreen()
{
	system("cls");
	system("color 0f");
}

void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		StGameResult GameResult = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResult);

		cout << endl << Tabs(2) << "Do You Want To Play Again ? Y / N ?";
		cin >> PlayAgain;
	} while (PlayAgain == 'y' || PlayAgain == 'Y');

}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}
