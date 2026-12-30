#include <iostream>
#include <iomanip>
#include <fstream>
#include <random>
#include <cstring>
using namespace std;

const int NAME_LEN = 30, SYMB_LEN = 4, COMP_NUM = 10;

void read_stocks(char[][SYMB_LEN], char[][NAME_LEN], double[]);
void select_stocks_buy(char[][SYMB_LEN], char[][NAME_LEN], double[], double&, int[]);
void select_stocks_sell(char[][SYMB_LEN], char[][NAME_LEN], double[], double&, int[]);
void simulate_day(char[][SYMB_LEN], char[][NAME_LEN], double[]);
void daily_recap(char[][SYMB_LEN], char[][NAME_LEN], double[], double&, int[]);
void final_recap(char[][SYMB_LEN], char[][NAME_LEN], double[], double&, int[]);
double calc_port(double[], double&, int[]);

int main() {
    char Ticker[COMP_NUM][SYMB_LEN] = {};
    char Company[COMP_NUM][NAME_LEN] = {};
    double Value[COMP_NUM] = {};

    read_stocks(Ticker, Company, Value);

    double Balance = 1000.00;
    int Stock[COMP_NUM] = {0};
    char cont = ' ';

    for (int day = 1; day <= 5; day++) {
        cout << "\033[1mDay " << day << "\033[0m\n" << endl;
        daily_recap(Ticker, Company, Value, Balance, Stock);

        while (cont != 'E') {
            cout << endl << "Input S to sell, B to buy, and E to end the day." << endl;
            cin >> cont;
            cont = toupper(cont);
            switch (cont)
            {
            case 'B':
                select_stocks_buy(Ticker, Company, Value, Balance, Stock);
                break;
            case 'S':
                select_stocks_sell(Ticker, Company, Value, Balance, Stock);
                break;
            default:
                if (cont == 'E') {
                    break;
                }
                else {
                    cout << "Invalid Input." << endl;
                    break;
                }
            }
    }
    cont = ' ';
    
    cout << endl << "End of Day " << day << endl;
    simulate_day(Ticker, Company, Value);
    }

    final_recap(Ticker, Company, Value, Balance, Stock);
    return 0;
};

void read_stocks(char Ticker[][SYMB_LEN], char Company[][NAME_LEN], double Value[]) {
    ifstream fin;
    fin.open("stocks.dat");

    if (fin.bad()) {
        cout << "Something went wrong its probably the filesystem.";
        exit(0);
    }

    char fin_char; 
    char fin_num_str[] = "         ";
    int i = 0, c = 0, s = 0, n = 0, d = 0;
    while (fin.get(fin_char)) {
        if (fin_char == '\n'){
            i++;
            s = 0;
            n = 0;
            d = 0;
            if (i%3 == 0) {
                Value[c] = atof(fin_num_str);
                for (int j = 0; j < 10; j++) {
                    fin_num_str[j] = '\0';
                }
                c++;
            }
        }

        else {
            switch (i%3)
            {
            case 0:
                Ticker[c][s] = fin_char;
                s++;
                break;
            case 1:
                Company[c][n] = fin_char;
                n++;
                break;
            default:
                fin_num_str[d] = fin_char;
                d++;
                break;
            }
        }
    }
    fin.close();
};
void select_stocks_buy(char Ticker[][SYMB_LEN], char Company[][NAME_LEN], double Value[], double& Balance, int Stock[]) {
    char input[SYMB_LEN];
    char options[SYMB_LEN];
    char yesno = ' ';
    bool cont = true;
    int c = 0, input_num = 0;

    while (cont == true) {
        cout << endl << "Select a company you want to buy stocks of by entering its Ticker Symbol: " << endl;
        cin >> input;
        for (int i = 0; i < SYMB_LEN; i++) {
            input[i] = toupper(input[i]);
        }

        while (c < COMP_NUM) {
            for (int s = 0; s < SYMB_LEN; s++) {
                options[s] = '\0';
            }
            for (int s = 0; s < SYMB_LEN; s++) {
                if (Ticker[c][s] != '\0') {
                    options[s] += Ticker[c][s];
                }
            }
            if (strncmp(input, options, SYMB_LEN) == 0) {
                break;
            }
            c++;
        }

        if (strncmp(input, options, SYMB_LEN) != 0) {
            cout << "Invalid Input" << endl;     
        }
        else {
            cout << "How many shares do you want to buy? " << "You can buy up to " << (int)(Balance/Value[c]) << " shares in ";
            for (int n = 0; n < NAME_LEN; n++) {
                if (Company[c][n] != '\0') {
                    cout << Company[c][n];
                }
            }
            cout << "." << endl;

            cin >> input_num;
            if (Balance < input_num * Value[c]) {
                cout << "The purchase failed because you do not have sufficient funds.\n";
            }
            else {
                    cout << fixed << setprecision(2) << "It will cost $" << input_num * Value[c] << ". You currently have a balance of $" << Balance << ". Press Y to approve of the transaction.\n";
                cin >> yesno;
                if ((yesno == 'y' || yesno == 'Y') && (Balance >= Stock[c] * Value[c])) {
                    Stock[c] += input_num;
                    Balance -= Stock[c] * Value[c];

                    cout << "Your balance is now $" << Balance << ".\n";
                }
                else {
                    cout << "Transaction canceled.\n";
                }
            }
        }
        
        cout << endl << "Press Y if you want to select another company. Press any key to exit." << endl;
        cin >> yesno;
        cont = (yesno == 'y' || yesno == 'Y') ? true : false;
        c = 0;
        for (int i = 0; i < SYMB_LEN; i++) {
            input[i] = '\0';
        }
    }
};
void select_stocks_sell(char Ticker[][SYMB_LEN], char Company[][NAME_LEN], double Value[], double& Balance, int Stock[]) {
    cout << endl << setw(SYMB_LEN) << left << "Ticker" << " | " << "Shares\n";
    cout << setfill('-') << setw((SYMB_LEN < 6) ? 9 : SYMB_LEN + 9) << right << "-+-" << "-----" << endl << setfill(' ');
    for (int c = 0; c < COMP_NUM; c++) {
        for (int s = 0; s < SYMB_LEN; s++) {
            if (Ticker[c][s] == '\0') {
                cout << ' ';
            }
            else {
                cout << Ticker[c][s];
            }
        } 
        cout << setw(9 - SYMB_LEN) << right <<" | ";
        cout << setw(5) << right << fixed << setprecision(0) << Stock[c] << endl;
    }
    cout << left << endl << "This is a chart of the shares that you own." << endl;

    char input[SYMB_LEN];
    char options[SYMB_LEN];
    char yesno = ' ';
    bool cont = true;
    int c = 0, input_num = 0;

    while (cont == true) {
        cout << endl << "Select a company you want to buy stocks of by entering its Ticker Symbol: \n";
        cin >> input;
        for (int i = 0; i < SYMB_LEN; i++) {
            input[i] = toupper(input[i]);
        }

        while (c < COMP_NUM) {
            for (int s = 0; s < SYMB_LEN; s++) {
                options[s] = '\0';
            }
            for (int s = 0; s < SYMB_LEN; s++) {
                if (Ticker[c][s] != '\0') {
                    options[s] += Ticker[c][s];
                }
            }
            if (strncmp(input, options, SYMB_LEN) == 0) {
                break;
            }
            c++;
        }

        if (strncmp(input, options, SYMB_LEN) != 0) {
            cout << "Invalid Input" << endl;     
        }
        else {
            cout << fixed << setprecision(0) << "How many shares do you want to sell? " << "You have " << Stock[c] << " shares from ";
            for (int n = 0; n < NAME_LEN; n++) {
                if (Company[c][n] != '\0') {
                    cout << Company[c][n];
                }
            }
            cout << "." << endl;

            cin >> input_num;
            if (input_num > Stock[c]) {
                cout << "You do not own that many shares to sell.\n";
            }
            else {
                cout << fixed << setprecision(2) << "The total is valued at $" << input_num * Value[c] << ". Press Y to approve of the transaction.\n";
                cin >> yesno;
                if ((yesno == 'y' || yesno == 'Y') && (input_num < Stock[c])) {
                    Stock[c] -= input_num;
                    Balance += input_num * Value[c];

                    cout << "Your balance is now $" << Balance << " and you have " << Stock[c] << " shares in ";
                    for (int n = 0; n < NAME_LEN; n++) {
                        if (Company[c][n] != '\0') {
                            cout << Company[c][n];
                        }
                    }
                    cout << " now.\n";
                }
                else {
                    cout << "Transaction canceled.\n";
                }
            }
        }
        
        c = 0;
        cout << endl << "Press Y if you want to select another company. Press any key to exit.\n" << endl;
        cin >> yesno;
        cont = (yesno == 'y' || yesno == 'Y') ? true : false;
    }
};
void simulate_day(char Ticker[][SYMB_LEN], char Company[][NAME_LEN], double Value[]) {
    random_device rd;
    mt19937 gen(rd());
    normal_distribution<> really(0.0, 30.0);

    double randnum = 0;
    cout << endl << setw(SYMB_LEN) << left << "Ticker" << " | " << right << "Stock Value" << " | " << "% Change" << endl << setfill('-') << setw((SYMB_LEN < 6) ? 9 : SYMB_LEN + 9) << right << "-+-" << setfill(' ') << "------------+---------\n"; 
    for (int c = 0; c < COMP_NUM; c++) {
        randnum = really(gen);
        Value[c] += Value[c] * (randnum/100);

        for (int s = 0; s < SYMB_LEN; s++) {
            if (Ticker[c][s] == '\0') {
                cout << ' ';
            }
            else {
                cout << Ticker[c][s];
            }
        } 
        cout << setw(9 - SYMB_LEN) << right <<" | ";
        cout << "$" << fixed << setw(10) << setprecision(2) << Value[c] << " | " << ((randnum >= 0) ? "\u001b[32m" : "\u001b[31m") << setw(7) << randnum << "%\u001b[0m" << endl;
    }
    cout << endl;
};
void daily_recap(char Ticker[][SYMB_LEN], char Company[][NAME_LEN], double Value[], double& Balance, int Stock[]) {
    cout << setw(SYMB_LEN) << left << "Ticker" << " |" << setw(NAME_LEN/2 + 4) << right << "Company" << setw(NAME_LEN/2) << right << "| " << "Stock Value | Shares \n" << setfill('-') << setw((SYMB_LEN < 6) ? 9 : SYMB_LEN + 9) << right << "-+-" << setw(NAME_LEN + 3) << right << "-+-" << "------------+-------" << endl << setfill(' ');
    for (int c = 0; c < COMP_NUM; c++) {
        for (int s = 0; s < SYMB_LEN; s++) {
            if (Ticker[c][s] == '\0') {
                cout << ' ';
            }
            else {
                cout << Ticker[c][s];
            }
        } 
        cout << setw(9 - SYMB_LEN) << right <<" | ";
        for (int n = 0; n < NAME_LEN; n++) {
            if (Company[c][n] == '\0') {
                cout << ' ';
            }
            else {
                cout << Company[c][n];
            }
        }
        cout << " | $" << setw(10) << right << fixed << setprecision(2) << Value[c] << " | " << setw(6) << Stock[c] << endl;
    }
    cout << endl << "Balance: $" << fixed << setprecision(2) << Balance << "\nNet total: $" << calc_port(Value, Balance, Stock) << endl << endl;
};
void final_recap(char Ticker[][SYMB_LEN], char Company[][NAME_LEN], double Value[], double& Balance, int Stock[]) {
    ofstream fout; 
    fout.open("account.dat");

    if (fout.bad()) {
        cout << "Something went wrong its probably the filesystem.";
        exit(0);
    }

    fout << setw(SYMB_LEN) << left << "Ticker" << " |" << setw(NAME_LEN/2 + 4) << right << "Company" << setw(NAME_LEN/2) << right << "| " << "Stock Value | Shares \n" << setfill('-') << setw((SYMB_LEN < 6) ? 9 : SYMB_LEN + 9) << right << "-+-" << setw(NAME_LEN + 3) << right << "-+-" << "------------+-------" << endl << setfill(' ');
    for (int c = 0; c < COMP_NUM; c++) {
        for (int s = 0; s < SYMB_LEN; s++) {
            if (Ticker[c][s] == '\0') {
                fout << ' ';
            }
            else {
                fout << Ticker[c][s];
            }
        } 
        fout << setw(9 - SYMB_LEN) << right <<" | ";
        for (int n = 0; n < NAME_LEN; n++) {
            if (Company[c][n] == '\0') {
                fout << ' ';
            }
            else {
                fout << Company[c][n];
            }
        }
        fout << " | $" << setw(10) << right << fixed << setprecision(2) << Value[c] << " | " << setw(6) << Stock[c] << endl;
    }
    fout << endl << "Balance: $" << fixed << setprecision(2) << Balance << "\nNet total: $" << calc_port(Value, Balance, Stock) << endl;

    fout.close();
};
double calc_port(double Value[], double& Balance, int Stock[]) {
    int Net_total = 0;
    for (int c = 0; c < COMP_NUM; c++) {
        Net_total += Value[c] * Stock[c];
    }

    return Net_total + Balance;
}
