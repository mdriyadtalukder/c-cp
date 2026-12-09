#include <bits/stdc++.h>
using namespace std;

// brute force

long long maximumSubarraySum(vector<int> &nums, int k)
{
    long long maxSum = 0;
    set<int> s;

    for (int i = 0; i <= (int)nums.size() - k; i++)
    {
        long long windowSum = 0;
        bool flag = true;

        for (int j = i; j < i + k; j++)
        {
            windowSum += nums[j];

            if (s.find(nums[j]) == s.end())
            {
                s.insert(nums[j]);
            }
            else
            {
                flag = false;
                break;
            }
        }

        if (flag)
        {
            maxSum = max(maxSum, windowSum);
        }

        s.clear();
    }

    return maxSum;
}

// optimal
long long maximumSubarraySum(vector<int> &nums, int k)
{
    unordered_map<int, int> m;
    long long ans = 0, fs = 0;
    for (int i = 0; i < k; i++)
    {
        m[nums[i]]++;
        fs += nums[i];
    }
    if (m.size() == k)
        ans = fs;
    for (int i = k; i < nums.size(); i++)
    {
        m[nums[i]]++;
        fs += nums[i] - nums[i - k];
        if (--m[nums[i - k]] == 0)
            m.erase(nums[i - k]);
        if (m.size() == k)
            ans = max(ans, fs);
    }
    return ans;
}