#include <bits/stdc++.h>
using namespace std;

// brute force
double findMaxAverage(vector<int> &nums, int k)
{
    double maxSum = INT_MIN;

    for (int i = 0; i <= (int)nums.size() - k; i++)
    {
        int windowSum = 0;
        for (int j = i; j < i + k; j++)
        {
            windowSum += nums[j];
        }
        maxSum = max(maxSum, (double)windowSum);
    }

    return maxSum / k;
}

// optimal
double findMaxAverage(vector<int> &nums, int k)
{

    double sum = 0, ans = 0;
    for (int i = 0; i < k; i++)
    {
        sum += nums[i];
    }
    ans = sum;
    for (int i = k; i < nums.size(); i++)
    {
        sum += nums[i] - nums[i - k];
        ans = max(ans, sum);
    }
    return ans / k;
}