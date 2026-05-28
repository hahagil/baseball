#include <stdexcept>

using namespace std;

struct GuessResult {
	bool solved;
	int strikes;
	int balls;
};

class Baseball {
public:
	GuessResult guess(const string& guessNumber) {
		assertIllegalArgument(guessNumber);

		int strikes = countStrikes(guessNumber);
		int balls = countBalls(guessNumber);
		return { strikes == 3, strikes, balls };
	}

	int countStrikes(const string& guessNumber) {
		int count = 0;
		for (int i = 0; i < 3; i++) {
			if (guessNumber[i] == question[i]) count++;
		}
		return count;
	}

	int countBalls(const string& guessNumber) {
		int count = 0;
		for (int i = 0; i < 3; i++) {
			if (guessNumber[i] == question[i]) continue;
			for (int j = 0; j < 3; j++) {
				if (guessNumber[i] == question[j]) { count++; break; }
			}
		}
		return count;
	}

	void assertIllegalArgument(const string& guessNumber) {
		if (guessNumber.length() != 3)
			throw length_error("Must be three numbers.");
		for (char ch : guessNumber) {
			if (ch >= '0' && ch <= '9') continue;
			throw invalid_argument("Must be numbers.");
		}
		if (isDuplicatedNumber(guessNumber))
			throw invalid_argument("Must not have same number.");
	}

	bool isDuplicatedNumber(const string& guessNumber) {
		if (guessNumber[0] == guessNumber[1] ||
			guessNumber[0] == guessNumber[2] ||
			guessNumber[1] == guessNumber[2])
			return true;
		return false;
	}

	Baseball(const string& question) : question(question) {
	}

private:
	string question;
};