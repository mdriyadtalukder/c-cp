#include <bits/stdc++.h>
using namespace std;

// brute force
long long countSubarrays(vector<int> &nums, int minK, int maxK)
{
    long long count = 0;
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        int currentMin = nums[i];
        int currentMax = nums[i];

        for (int j = i; j < n; j++)
        {
            currentMin = min(currentMin, nums[j]);
            currentMax = max(currentMax, nums[j]);

            // Once min drops below minK or max exceeds maxK, stop extending
            if (currentMin < minK || currentMax > maxK)
                break;

            if (currentMin == minK && currentMax == maxK)
            {
                count++;
            }
        }
    }

    return count;
}
// optimal
long long countSubarrays(vector<int> &nums, int mink, int maxk)
{
    long long ans = 0;

    int minkPosition = -1;
    int maxkPosition = -1;
    int culpritIdx = -1;

    for (int i = 0; i < nums.size(); i++)
    {

        if (nums[i] < mink || nums[i] > maxk)
            culpritIdx = i;

        if (nums[i] == mink)
            minkPosition = i;

        if (nums[i] == maxk)
            maxkPosition = i;

        long long smaller = min(minkPosition, maxkPosition);
        long long temp = smaller - culpritIdx;

        ans += (temp <= 0) ? 0 : temp;
    }

    return ans;
}
