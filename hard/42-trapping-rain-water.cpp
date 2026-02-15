/*
Given n non-negative integers representing an elevation map where the width of each bar is 1,
compute how much water it can trap after raining.

Example 1:
Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]
Output: 6
Explanation: The above elevation map (black section) is represented by array [0,1,0,2,1,0,1,3,2,1,2,1].
In this case, 6 units of rain water (blue section) are being trapped.

Example 2:
Input: height = [4,2,0,3,2,5]
Output: 9

Constraints:
n == height.length
1 <= n <= 2 * 104
0 <= height[i] <= 105

Approach 1: Brute Force (getMaxLR,totalWaterTrapped1)
This is a brute force approach in which for every value in the array we find lmax and rmax which is the tallest building
to the left for every value at ith index and similarly we find the tallest building to the right for every value. After finding the lmax
and rmax we can calculate the water tapped between the two buildings that is between two values.
For example: let us suppose we have our index at 1 of the array which is 2 so the lmax will be 4 and rmax will be 5. Now since array
represent the height of the buildings, the space where water can be filled at the top of the building at index 1 will the 2. The water is
filled between lmax and rmax and we already have height of the building at index 1 which is 2 so the space left to fill is 2 cause if we fill
and water reaches beyond the minimum height between the lmax and rmax which is 4,5 it will overflow from the left hand side. So from this we
get a formula which min(lmax,rmax) - height[i] to get the space filled with water.

lets apply it to the example 4,2,0,3,2,5
-> i=0 - lmax = 4, rmax = 5, height[0] = 4 -- min(4,5) - 4 = 0
-> i=1 - lmax = 4, rmax = 5, height[1] = 2 -- min(4,5) - 2 = 2
-> i=2 - lmax = 4, rmax = 5, height[2] = 0 -- min(4,5) - 0 = 4
-> i=3 - lmax = 4, rmax = 5, height[3] = 3 -- min(4,5) - 3 = 1
-> i=4 - lmax = 4, rmax = 5, height[4] = 2 -- min(4,5) - 2 = 2
-> i=5 - lmax = 4, rmax = 5, height[5] = 5 -- min(4,5) - 5 = 0
adding them all we get 9 as the answer

Time Complexity: O(n^2)
Space Complexity: O(1)


Approach 2: Optimized approach (totalWaterTrapped2)
This is a optimial approach of solving the problem reducing the time complexity. So in this approach we have used extra space of calcualting
the max left and max right for each element at ith index, its just like the previous step but in this case we are not calcuating the lmax and rmax
again and again for each ith index.
So to calculate the lmax we initialised lmax variable with an array of size n and 0th index with first value of the height array and for each interation
starting from 1 till n-1, so to get the value of the current element we compare the previous indexed element of lmax to the current indexed of the height array
and store the max value to the current index of the lmax.
For example: lets apply it to 4,2,0,3,2,5
-> initally lmax = [] lmax[0] = 4
-> i=1 - lmax[i] = max(lmax[i-1],height[i]) -- lmax[1] = max(lmax[1-1],height[1]) = max(4,2) = 4
-> i=2 - lmax[i] = max(lmax[i-1],height[i]) -- lmax[2] = max(lmax[2-1],height[2]) = max(4,0) = 4
-> i=3 - lmax[i] = max(lmax[i-1],height[i]) -- lmax[3] = max(lmax[3-1],height[3]) = max(4,3) = 4
-> i=4 - lmax[i] = max(lmax[i-1],height[i]) -- lmax[4] = max(lmax[4-1],height[4]) = max(4,2) = 4
-> i=5 - lmax[i] = max(lmax[i-1],height[i]) -- lmax[5] = max(lmax[5-1],height[5]) = max(4,5) = 5
lmax = [4,4,4,4,4,5]
Similarily we will do it for rmax from n-1 to 0 in reverse order
-> initally rmax = [] rmax[5] = 5
-> i=4 - rmax[i] = max(rmax[i+1],height[i]) -- rmax[4] = max(rmax[4+1],height[4]) = max(5,2) = 5
-> i=3 - rmax[i] = max(rmax[i+1],height[i]) -- rmax[3] = max(rmax[3+1],height[3]) = max(5,3) = 5
-> i=2 - rmax[i] = max(rmax[i+1],height[i]) -- rmax[2] = max(rmax[2+1],height[2]) = max(5,0) = 5
-> i=1 - rmax[i] = max(rmax[i+1],height[i]) -- rmax[1] = max(rmax[1+1],height[1]) = max(5,2) = 5
-> i=0 - rmax[i] = max(rmax[i+1],height[i]) -- rmax[0] = max(rmax[0+1],height[0]) = max(5,4) = 5
rmax = [5,5,5,5,5,5]

After getting the two array for lmax and rmax now we can directly solve it using one loop with the same formula
min(lmax[i],rmax[i])-height[i] as these two arrays acts as the maximum height to the left and right hand side for
each element.
-> i=0 - min(lmax[0],rmax[0]) - height[0] = min(4,5) - 4 = 0
-> i=1 - min(lmax[1],rmax[1]) - height[1] = min(4,5) - 2 = 2
-> i=2 - min(lmax[2],rmax[2]) - height[2] = min(4,5) - 0 = 4
-> i=3 - min(lmax[3],rmax[3]) - height[3] = min(4,5) - 3 = 1
-> i=4 - min(lmax[4],rmax[4]) - height[4] = min(4,5) - 2 = 2
-> i=5 - min(lmax[5],rmax[5]) - height[5] = min(5,5) - 5 = 0
Summing them will give = 0+2+4+1+2+0 = 9

Time Complexity: O(n)
Space Complexity: O(n)

Approach 3: Two Pointer Approach
This is the optimal approach with no space used. In this case we have used two pointer approach where i starts from 0 and j starts from n-1 and then we have two
variables lmax and rmax variable that maintain the maximum height at both ends. So for each iteration we calculate lmax and rmax by comparing their values with
height of the current index at i and j. For lmax we use ith index and rmax we use jth index to calculate the max height on each side. After which we decide weather
have deduct height from lmax or rmax. if lmax is less than rmax then we use lmax-height[i] and increase i by 1 and if rmax is less than lmax then we use rmax-height[j]
and reduce the j by 1 as if the left hand side is minimum it will limit the amount of water than can be hold so we have increment i by 1 to move further as we have
largest height to the right hand side but if right hand side is minimum then it will limit the amount of water that we can be hold so that is by j is reduced by 1 as
left hand side has the maximum height.

Time Complexity: O(n)
Space Complexity: O(1)
*/
#include <iostream>
using namespace std;

// struct Values
// {
//     int lmax;
//     int rmax;
// };

void userInput(int *&arr, int &n)
{
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
}

// Values getMaxLR(int *&arr, int &mid, int &n)
// {
//     Values result;
//     result.lmax = arr[mid];
//     result.rmax = arr[mid];
//     for (int i = 0; i <= mid; i++)
//     {
//         result.lmax = max(result.lmax, arr[i]);
//     }
//     for (int i = mid + 1; i < n; i++)
//     {
//         result.rmax = max(result.rmax, arr[i]);
//     }
//     return result;
// }

// int totalWaterTrapped1(int *&arr, int &n)
// {
//     int ans = 0;
//     for (int i = 0; i < n; i++)
//     {
//         Values mx = getMaxLR(arr, i, n);
//         ans += min(mx.lmax, mx.rmax) - arr[i];
//     }
//     return ans;
// }

// int totalWaterTrapped2(int *&arr, int &n)
// {
//     int *lmax = new int[n];
//     int *rmax = new int[n];
//     int ans = 0;
//     lmax[0] = arr[0];
//     rmax[n - 1] = arr[n - 1];
//     for (int i = 1; i < n; i++)
//     {
//         lmax[i] = max(lmax[i - 1], arr[i]);
//     }
//     for (int i = n - 2; i >= 0; i--)
//     {
//         rmax[i] = max(rmax[i + 1], arr[i]);
//     }
//     for (int i = 0; i < n; i++)
//     {
//         ans += min(lmax[i], rmax[i]) - arr[i];
//     }
//     return ans;
// }

int totalWaterTrapped(int *&arr, int &n)
{
    int i = 0;
    int j = n - 1;
    int ans = 0;
    int lmax = 0;
    int rmax = 0;
    while (i < j)
    {
        lmax = max(lmax, arr[i]);
        rmax = max(rmax, arr[j]);
        if (lmax < rmax)
        {
            ans += lmax - arr[i];
            i++;
        }
        else
        {
            ans += rmax - arr[j];
            j--;
        }
    }
    return ans;
}

int main()
{
    int n;
    cin >> n;
    int *arr = new int[n];
    userInput(arr, n);
    cout << totalWaterTrapped(arr, n) << endl;
}