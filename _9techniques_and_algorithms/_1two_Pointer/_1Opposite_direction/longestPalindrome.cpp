#include <bits/stdc++.h>
using namespace std;

// brute force
bool isPal(string s)
{
    string temp = s;
    reverse(temp.begin(), temp.end());
    return s == temp;
}

string longestPalindrome(string s)
{
    string l;

    for (int i = 0; i < s.size(); i++)
    {
        for (int j = i; j < s.size(); j++)
        {

            string sub = s.substr(i, j - i + 1);

            if (isPal(sub))
            {
                if (l.size() < sub.size())
                {
                    l = sub;
                }
            }
        }
    }

    return l;
}

// optimal
string longestPalindrome(string s)
{
    int n = s.size();
    int start = 0, maxLen = 1;

    for (int i = 0; i < n; i++)
    {
        // Odd-length palindromes (single character center)
        int len1 = expand(s, i, i);
        // Even-length palindromes (two character center)
        int len2 = expand(s, i, i + 1);

        int len = max(len1, len2);
        if (len > maxLen)
        {
            maxLen = len;
            // Calculate start index from center and length
            start = i - (len - 1) / 2;
        }
    }

    return s.substr(start, maxLen);
}

// Expands from center and returns the length of the longest palindrome
int expand(string &s, int left, int right)
{
    while (left >= 0 && right < (int)s.size() && s[left] == s[right])
    {
        left--;
        right++;
    }
    // right - left - 1 gives the length of the palindrome
    return right - left - 1;
}