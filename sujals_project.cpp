// --- Preprocessor Directives ---
// These lines tell the compiler to include standard C++ library files.
// We need these files to use features like printing to the console (iostream),
// storing sequences of data (vector), working with text (string), and
// handling input errors (limits).

#include <iostream>
#include <vector>
#include <string>
#include <limits>


// --- Global Constants ---
// These are fixed values used throughout the program. Using constants makes the
// code easier to read and update. If the fee or login attempts need to change,
// we only have to change the value in one place.

const int MAX_LOGIN_ATTEMPTS = 3;
const double WITHDRAWAL_FEE = 5.00;
const double DAILY_WITHDRAWAL_LIMIT = 10000.00;


// --- Data Structure Definitions ---

/**
 * @struct Account
 * @brief This structure is a custom data type that groups all the information
 * related to a single bank account into one convenient variable. This makes
 * it easy to pass all of a user's data to different functions.
 */
struct Account {
    // A string to hold the full name of the account owner.
    std::string ownerName;

    // A vector of strings to hold the PIN. As per the PDF requirement, this
    // is a list-like structure to allow for 'pop' and 'push' operations.
    std::vector<std::string> pin_list;

    // A double-precision floating-point number to store the account balance.
    double balance = 0.0;

    // A vector of strings to keep a log of all transactions made.
    std::vector<std::string> transaction_log;

    // A double to track the total amount withdrawn in the current session
    // to enforce the daily withdrawal limit.
    double withdrawn_today = 0.0;
};


/**
 * @struct SessionData
 * @brief This structure holds information about the current user session,
 * which will be displayed in a summary when the user exits the program.
 */
struct SessionData {
    // The number of withdrawal transactions made during the session.
    int withdrawals_made = 0;

    // The number of deposit transactions made during the session.
    int deposits_made = 0;

    // The balance of the account when the session started.
    double starting_balance = 0.0;
};


// --- Forward Declarations ---
// This tells the compiler that these functions exist before it sees their full
// definitions. This allows us to call them from other functions, regardless of
// their order in the file, which helps with code organization.

void display_header(const std::string& title);
void press_enter_to_continue();
void clear_screen();


// #############################################################################
//
//                      UTILITY AND HELPER FUNCTIONS
//
// #############################################################################

/**
 * @brief This function clears the console screen to keep the display tidy.
 *
 * @details It works on both Windows (by running the "cls" command) and on
 * Linux/macOS (by running the "clear" command). This is a common
 * technique for making console applications look cleaner as they
 * move from one screen to the next.
 */
void clear_screen() {
    // The `#ifdef` is a preprocessor directive that checks if a certain
    // flag is defined during compilation. `_WIN32` is commonly defined
    // by compilers on Windows.
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


/**
 * @brief This function pauses the program and waits for the user to press Enter.
 *
 * @details It's very important for letting the user read messages on the screen
 * (like "Login successful!") before the screen clears. It first
 * clears any leftover characters from the input buffer with `cin.ignore()`
 * and then waits for a new key press with `cin.get()`. This two-step
 * process is a robust way to handle console input in C++.
 */
void press_enter_to_continue() {
    std::cout << "\n\nPress Enter to continue...";

    // This line is crucial. It tells the input stream to ignore a large
    // number of characters, or until it finds a newline character. This
    // clears out any leftover input from previous `cin >>` calls.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // This line waits for the user to press a single key (in this case, Enter).
    std::cin.get();
}


/**
 * @brief This function displays a consistent header for each screen of the ATM.
 *
 * @details Using a consistent header helps the user know which part of the
 * application they are currently using, making the program easier
 * to navigate and giving it a more polished, professional look.
 *
 * @param title The title string to be displayed within the header.
 */
void display_header(const std::string& title) {
    clear_screen();
    std::cout << "========================================\n";
    std::cout << "==          SUJAL'S BANK ATM          ==\n";
    std::cout << "========================================\n";
    std::cout << "  Screen: " << title << "\n";
    std::cout << "----------------------------------------\n\n";
}


// #############################################################################
//
//                  ACCOUNT SETUP AND LOGIN FUNCTIONS
//
// #############################################################################

/**
 * @brief This function guides the user through creating a new account.
 *
 * @details It is called only once when the program starts. It gathers the
 * user's name, a 4-digit PIN, and an initial deposit amount.
 * It includes `while` loops to make sure the user's input is valid
 * before proceeding.
 *
 * @param user_account This is a "pass-by-reference" parameter (note the '&').
 * This means the function can directly modify the original
 * `user_account` variable from the `main` function.
 */
void setup_new_account(Account& user_account) {
    display_header("New Account Setup");

    std::cout << "Welcome! Let's create your bank account.\n\n";
    std::cout << "Please enter your full name: ";
    std::getline(std::cin, user_account.ownerName);

    std::string temp_pin;
    while (true) {
        std::cout << "Please create a 4-digit PIN for your account: ";
        std::cin >> temp_pin;

        // Validation: The PIN must be 4 characters long and contain only numbers.
        if (temp_pin.length() == 4 && temp_pin.find_first_not_of("0123456789") == std::string::npos) {
            user_account.pin_list.push_back(temp_pin);
            break; // Exit the loop if the PIN is valid.
        }
        std::cout << "Error: PIN must be exactly 4 numbers. Please try again.\n";
    }

    double initial_deposit;
    while (true) {
        std::cout << "To activate your account, please make an initial deposit: ";
        std::cin >> initial_deposit;
        
        // Validation: Check if the input operation failed (e.g., user typed text)
        // and if the amount is a positive number.
        if (!std::cin.fail() && initial_deposit > 0) {
            user_account.balance = initial_deposit;
            // Log the very first transaction.
            user_account.transaction_log.push_back("+" + std::to_string(initial_deposit) + " (Initial Deposit)");
            break; // Exit the loop on valid deposit.
        }
        std::cout << "Error: Invalid deposit amount. Please enter a positive number.\n";
        std::cin.clear(); // This function clears any error flags from cin.
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // This discards the bad input.
    }
    
    std::cout << "\nAccount created successfully!\n";
    press_enter_to_continue();
}

/**
 * @brief This function handles the user login process.
 *
 * @details It provides security for the ATM by allowing only 3 attempts to
 * enter the correct PIN. If the user fails 3 times, the program
 * will lock and exit to prevent unauthorized access.
 *
 * @param currentUser This is the user's account data, used to check if the
 * entered PIN is correct. It is passed as `const` because
 * this function should only read the PIN, not change it.
 * @return Returns `true` if the login is successful, and `false` otherwise.
 */
bool perform_login(const Account& currentUser) {
    display_header("Login");
    std::string entered_pin;
    int login_attempts = 0;

    while (login_attempts < MAX_LOGIN_ATTEMPTS) {
        std::cout << "Welcome, " << currentUser.ownerName << ".\n";
        std::cout << "Please enter your PIN: ";
        std::cin >> entered_pin;

        // Compare the entered PIN to the one stored in the account's pin_list.
        if (!currentUser.pin_list.empty() && entered_pin == currentUser.pin_list[0]) {
            std::cout << "\nLogin successful!\n";
            press_enter_to_continue();
            return true;
        } else {
            login_attempts++;
            std::cout << "\nIncorrect PIN. Try again.\n";
            if (MAX_LOGIN_ATTEMPTS - login_attempts > 0) {
                std::cout << "You have " << MAX_LOGIN_ATTEMPTS - login_attempts << " attempt(s) remaining.\n\n";
            }
        }
    }

    std::cout << "\nToo many wrong attempts. Account locked for security.\n";
    press_enter_to_continue();
    return false;
}


// #############################################################################
//
//                       CORE ATM FEATURE FUNCTIONS
//
// #############################################################################

/**
 * @brief This function displays the user's current account balance.
 *
 * @param currentUser The user's account data.
 */
void show_balance(const Account& currentUser) {
    display_header("Check Balance");
    std::cout << "Your current account balance is: " << currentUser.balance << "\n";
}

/**
 * @brief This function handles depositing money into the account.
 *
 * @details It asks for an amount, validates it, adds it to the balance,
 * and records the transaction in the log.
 *
 * @param currentUser A reference to the user's account, which will be modified.
 * @param session A reference to the session data to track the number of deposits.
 */
void deposit_cash(Account& currentUser, SessionData& session) {
    display_header("Deposit Cash");
    double deposit_amount;
    std::cout << "Enter amount to deposit: ";
    std::cin >> deposit_amount;

    if (std::cin.fail() || deposit_amount <= 0) {
        std::cout << "Invalid amount. Deposit cancelled.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    currentUser.balance += deposit_amount;
    currentUser.transaction_log.push_back("+" + std::to_string(deposit_amount) + " (Deposit)");
    session.deposits_made++;

    std::cout << "Deposit successful.\n";
    std::cout << "Your new balance is: " << currentUser.balance << "\n";
}

/**
 * @brief This function handles withdrawing money from the account.
 *
 * @details It includes several important checks: that the input is valid,
 * that the withdrawal does not exceed the daily limit, and that
 * the user has enough money to cover the withdrawal plus the fee.
 *
 * @param currentUser A reference to the user's account, which will be modified.
 * @param session A reference to the session data to track withdrawals.
 */
void withdraw_cash(Account& currentUser, SessionData& session) {
    display_header("Withdraw Cash");
    double withdraw_amount;
    std::cout << "Enter amount to withdraw: ";
    std::cin >> withdraw_amount;

    // Check 1: Input must be a valid, positive number.
    if (std::cin.fail() || withdraw_amount <= 0) {
        std::cout << "Invalid amount. Withdrawal cancelled.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    
    // Check 2: Withdrawal must not exceed the daily limit.
    if (currentUser.withdrawn_today + withdraw_amount > DAILY_WITHDRAWAL_LIMIT) {
        std::cout << "Transaction failed: This would exceed your daily limit of "
                  << DAILY_WITHDRAWAL_LIMIT << ".\n";
        std::cout << "You have already withdrawn " << currentUser.withdrawn_today << " today.\n";
        return;
    }

    // Check 3: User must have enough money for the withdrawal plus the fee.
    if (withdraw_amount + WITHDRAWAL_FEE > currentUser.balance) {
        std::cout << "Insufficient balance. You need at least " 
                  << (withdraw_amount + WITHDRAWAL_FEE) << " for this transaction.\n";
        return;
    }
    
    // If all checks pass, process the transaction.
    currentUser.balance -= withdraw_amount;
    currentUser.balance -= WITHDRAWAL_FEE;
    currentUser.withdrawn_today += withdraw_amount;
    session.withdrawals_made++;

    // Log both the withdrawal and the fee as separate transactions.
    currentUser.transaction_log.push_back("-" + std::to_string(withdraw_amount) + " (Withdraw)");
    currentUser.transaction_log.push_back("-" + std::to_string(WITHDRAWAL_FEE) + " (Service Fee)");

    std::cout << "Please collect your cash.\n";
    std::cout << "A service fee of " << WITHDRAWAL_FEE << " has been applied.\n";
    std::cout << "Your remaining balance is: " << currentUser.balance << "\n";
}

/**
 * @brief This function allows the user to change their PIN.
 *
 * @details It requires the user to enter their current PIN for security before
 * they can set a new one. It then uses the required 'pop' and 'push'
 * logic from the PDF to update the PIN in the `pin_list`.
 *
 * @param currentUser A reference to the user's account, which will be modified.
 */
void change_pin(Account& currentUser) {
    display_header("Change PIN");
    std::string current_pin_check;
    std::cout << "For security, please enter your current PIN: ";
    std::cin >> current_pin_check;

    if (currentUser.pin_list.empty() || current_pin_check != currentUser.pin_list[0]) {
        std::cout << "Incorrect PIN. No changes were made.\n";
        return;
    }

    std::string new_pin1, new_pin2;
    std::cout << "Enter your new 4-digit PIN: ";
    std::cin >> new_pin1;
    std::cout << "Enter the new PIN again to confirm: ";
    std::cin >> new_pin2;

    if (new_pin1.length() != 4 || new_pin1.find_first_not_of("0123456789") != std::string::npos) {
        std::cout << "Error: New PIN must be exactly 4 numbers.\n";
        return;
    }

    if (new_pin1 == new_pin2) {
        // As required by the PDF: remove the old PIN, then add the new one.
        currentUser.pin_list.pop_back(); // Removes the only element.
        currentUser.pin_list.push_back(new_pin1); // Adds the new one.
        std::cout << "PIN updated successfully.\n";
    } else {
        std::cout << "The new PINs did not match. No changes were made.\n";
    }
}

/**
 * @brief This function displays the last 5 transactions from the log.
 *
 * @details This is the "Mini Statement" feature. It calculates where to start
 * printing from in the transaction log to make sure only the most
 * recent transactions are shown to the user.
 *
 * @param currentUser The user's account data to read from.
 */
void show_mini_statement(const Account& currentUser) {
    display_header("Mini Statement");
    if (currentUser.transaction_log.empty()) {
        std::cout << "No transactions to show.\n";
    } else {
        std::cout << "Showing last 5 transactions:\n";
        std::cout << "----------------------------\n";
        
        int start_index = 0;
        if (currentUser.transaction_log.size() > 5) {
            start_index = currentUser.transaction_log.size() - 5;
        }

        // Loop from the calculated start index to the end of the log.
        for (size_t i = start_index; i < currentUser.transaction_log.size(); ++i) {
            std::cout << "  " << currentUser.transaction_log[i] << "\n";
        }
        std::cout << "----------------------------\n";
        std::cout << "Final Balance: " << currentUser.balance << "\n";
    }
}

/**
 * @brief Displays a summary of the user's session upon exiting.
 *
 * @details This function is called just before the program terminates. It
 * provides a nice summary of the activities performed during the session.
 *
 * @param currentUser The user's final account state.
 * @param session The data collected during the session.
 */
void show_session_summary(const Account& currentUser, const SessionData& session) {
    display_header("Session Summary");
    std::cout << "Thank you for banking with us, " << currentUser.ownerName << "!\n\n";
    std::cout << "Here is a summary of your session:\n";
    std::cout << "----------------------------------------\n";
    std::cout << "  Starting Balance: " << session.starting_balance << "\n";
    std::cout << "  Ending Balance:   " << currentUser.balance << "\n\n";
    std::cout << "  Deposits Made:    " << session.deposits_made << "\n";
    std::cout << "  Withdrawals Made: " << session.withdrawals_made << "\n";
    std::cout << "----------------------------------------\n";
}


// #############################################################################
//
//                        MAIN MENU AND PROGRAM FLOW
//
// #############################################################################

/**
 * @brief This is a small helper function that just prints the menu options.
 *
 * @details Separating the printing of the menu from the logic that handles
 * the user's choice makes the main loop cleaner and easier to read.
 */
void print_main_menu_options() {
    std::cout << "1. Check Balance\n";
    std::cout << "2. Withdraw Cash\n";
    std::cout << "3. Deposit Cash\n";
    std::cout << "4. Change PIN\n";
    std::cout << "5. Mini Statement\n";
    std::cout << "6. Exit\n";
    std::cout << "----------------------------------------\n";
}

/**
 * @brief This function displays the main menu and handles the user's choice.
 *
 * @details This is the core of the program after the user logs in. It runs
 * a `while` loop that continuously shows the menu and waits for
 * user input. A `switch` statement is used to call the correct
 * function based on the user's selection.
 *
 * @param currentUser A reference to the user's account, so that actions can be
 * performed on it.
 * @param session A reference to the session data, to be updated by transactions.
 */
void show_main_menu(Account& currentUser, SessionData& session) {
    int choice = 0;
    while (true) {
        display_header("Main Menu");
        print_main_menu_options();
        std::cout << "Enter your choice: ";
        
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "\nInvalid choice. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            press_enter_to_continue();
            continue; // Skip the switch and restart the loop.
        }

        switch (choice) {
            case 1:
                show_balance(currentUser);
                break;
            case 2:
                withdraw_cash(currentUser, session);
                break;
            case 3:
                deposit_cash(currentUser, session);
                break;
            case 4:
                change_pin(currentUser);
                break;
            case 5:
                show_mini_statement(currentUser);
                break;
            case 6:
                show_session_summary(currentUser, session);
                return; // Exit the function, which will end the program.
            default:
                std::cout << "\nInvalid choice. Please try again.\n";
                break;
        }
        press_enter_to_continue();
    }
}

/**
 * @brief This is the main function where the program execution begins.
 *
 * @details It controls the overall flow of the application. It creates the
 * main `Account` variable, then calls the functions for setup
 * and login in the correct order. If the login is successful,
 * it then calls the main menu function.
 */
int main() {
    // Create an instance of the Account struct to hold all our data.
    Account user_account;
    SessionData current_session;
    
    // Step 1: Guide the user through creating their account.
    setup_new_account(user_account);

    // Record the starting balance for the session summary.
    current_session.starting_balance = user_account.balance;

    // Step 2: Require the user to log in successfully.
    bool is_logged_in = perform_login(user_account);

    // Step 3: If login was successful, show the main application menu.
    // If the login failed, the program will skip this and end.
    if (is_logged_in) {
        show_main_menu(user_account, current_session);
    }

    return 0; // The program ends here. A return value of 0 indicates success.
}

