#include <bits/stdc++.h>
using namespace std;
// brute force
vector<int> findAnagrams(string s, string p)
{
    vector<int> freqS(26, 0), freqP(26, 0);
    vector<int> v;
    if (p.size() > s.size())
        return v;
    int k = p.size();
    for (int i = 0; i < k; i++)
    {
        freqP[p[i] - 'a']++;
    }
    for (int i = 0; i <= s.size() - k; i++)
    {
        fill(freqS.begin(), freqS.end(), 0);
        for (int j = i; j < i + k; j++)
        {
            freqS[s[j] - 'a']++;
        }
        if (freqS == freqP)
            v.push_back(i);
    }
    return v;
}

// optimal
vector<int> findAnagrams(string s, string p)
{
    vector<int> freqS(26, 0), freqP(26, 0);
    vector<int> v;
    if (p.size() > s.size())
        return v;
    for (char c : p)
    {
        freqP[c - 'a']++;
    }
    int k = p.size();
    for (int i = 0; i < k; i++)
    {
        freqS[s[i] - 'a']++;
    }
    if (freqS == freqP)
        v.push_back(0);
    for (int i = k; i < s.size(); i++)
    {
        freqS[s[i] - 'a']++;
        freqS[s[i - k] - 'a']--;
        if (freqS == freqP)
            v.push_back(i - k + 1);
    }
    return v;
}
