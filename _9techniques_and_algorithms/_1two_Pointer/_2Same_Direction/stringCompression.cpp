#include <bits/stdc++.h>
using namespace std;
// brute force
int compress(vector<char> &chars)
{

    string s = "";
    s += chars[0];

    int c = 1;

    for (int i = 1; i < chars.size(); i++)
    {
        if (chars[i] != chars[i - 1])
        {
            if (c > 1)
                s += to_string(c);

            s += chars[i];
            c = 1;
        }
        else
        {
            c++;
        }
    }

    if (c > 1)
        s += to_string(c);

    for (int i = 0; i < s.size(); i++)
    {
        chars[i] = s[i];
    }

    return s.size();
}
// optimal
int compress(vector<char> &chars)
{
    int write = 0;
    int read = 0;

    while (read < chars.size())
    {
        char currentChar = chars[read];
        int count = 0;

        // Count consecutive occurrences
        while (read < chars.size() && chars[read] == currentChar)
        {
            read++;
            count++;
        }

        // Write the character
        chars[write++] = currentChar;

        // Write the count digits if count > 1
        if (count > 1)
        {
            string countStr = to_string(count);
            for (char c : countStr) // if count is // "12"..then 1st push 1 then 2..
            {
                chars[write++] = c;
            }
        }
    }

    return write;
}