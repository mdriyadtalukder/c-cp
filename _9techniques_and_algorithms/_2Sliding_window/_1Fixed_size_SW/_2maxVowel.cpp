#include <bits/stdc++.h>
using namespace std;

// brute force

int maxVowels(string s, int k)
{
    int maxVowels = 0;
    string vowels = "aeiou";

    for (int i = 0; i <= (int)s.size() - k; i++)
    {
        int count = 0;
        // Count vowels in substring starting at i with length k
        for (int j = i; j < i + k; j++)
        {
            if (vowels.find(s[j]) != string::npos)
            {
                count++;
            }
        }
        maxVowels = max(maxVowels, count);
    }

    return maxVowels;
}

// optimal
int maxVowels(string s, int k)
{
    // Quick vowel lookup using a boolean array
    bool isVowel[128] = {};
    isVowel['a'] = isVowel['e'] = isVowel['i'] = isVowel['o'] = isVowel['u'] = true;

    // Count vowels in the first window
    int currentCount = 0;
    for (int i = 0; i < k; i++)
    {
        if (isVowel[s[i]])
            currentCount++;
    }

    int maxVowels = currentCount;

    // Slide the window across the rest of the string
    for (int i = k; i < (int)s.size(); i++)
    {
        // Remove outgoing character, add incoming character
        if (isVowel[s[i - k]])
            currentCount--;
        if (isVowel[s[i]])
            currentCount++;
        maxVowels = max(maxVowels, currentCount);
    }

    return maxVowels;
}