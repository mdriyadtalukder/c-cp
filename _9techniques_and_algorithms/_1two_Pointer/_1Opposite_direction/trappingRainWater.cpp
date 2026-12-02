#include <bits/stdc++.h>
using namespace std;

// brute force
int trap(vector<int> &height)
{
    int n = height.size();
    int totalWater = 0;

    for (int i = 0; i < n; i++)
    {
        // Find the tallest bar to the left (including i)
        int maxLeft = 0;
        for (int j = 0; j <= i; j++)
        {
            maxLeft = max(maxLeft, height[j]);
        }

        // Find the tallest bar to the right (including i)
        int maxRight = 0;
        for (int j = i; j < n; j++)
        {
            maxRight = max(maxRight, height[j]);
        }

        // Water above this bar
        totalWater += min(maxLeft, maxRight) - height[i];
    }

    return totalWater;
}

// optimal
int trap(vector<int> &height)
{
    int left = 0, right = height.size() - 1;
    int leftMax = 0, rightMax = 0;
    int totalWater = 0;

    while (left < right)
    {
        if (height[left] < height[right])
        {
            // Left side is the bottleneck
            if (height[left] >= leftMax)
            {
                leftMax = height[left];
            }
            else
            {
                totalWater += leftMax - height[left];
            }
            left++;
        }
        else
        {
            // Right side is the bottleneck
            if (height[right] >= rightMax)
            {
                rightMax = height[right];
            }
            else
            {
                totalWater += rightMax - height[right];
            }
            right--;
        }
    }

    return totalWater;
}