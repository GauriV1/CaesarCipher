#include <iostream>
using namespace std;

const int maxchar = 'z';
const int minchar = ' ';
const int charrange = 1 + maxchar - minchar;

char safemod(int val, int mod) {
  int modval = val % mod;
  if (modval < 0) {
    modval += mod;
  }
  return char(modval);
}

string encode(const string message, const string key) {
  string result;
  for (int i = 0; i < message.size(); i++) {
    int m = message[i] - minchar;
    int k = key[i % key.size()] - minchar;
    int val = (m + k) % charrange;
    result += char(val + minchar);
  }
  return result;
}


string decode(const string cipher, const string key) {
  string result;
  for (int i = 0; i < cipher.size(); i++) {
    int c = cipher[i] - minchar;
    int k = key[i % key.size()] - minchar;
    int val = safemod(c - k, charrange);
    result += char(val + minchar);
  }
  return result;
}


int main() {
  string key, message;
  char choice;

  cout << "Enter key: ";
  getline(cin, key);

  cout << "Enter message: ";
  getline(cin, message);

  cout << "Do you want to Encode (e) or Decode (d)? ";
  cin >> choice;

  if (choice == 'e') {
    cout << "Encoded Message: " << encode(message, key) << endl;
  } else if (choice == 'd') {
    cout << "Decoded Message: " << decode(message, key) << endl;
  } else {
    cout << "Invalid choice." << endl;
  }

  return 0;
}

