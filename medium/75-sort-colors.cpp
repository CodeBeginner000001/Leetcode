/**
Given an array nums with n objects colored red, white, or blue, sort them in-place so that objects of the
same color are adjacent, with the colors in the order red, white, and blue.

We will use the integers 0, 1, and 2 to represent the color red, white, and blue, respectively.

You must solve this problem without using the library's sort function.



Example 1:

Input: nums = [2,0,2,1,1,0]
Output: [0,0,1,1,2,2]
Example 2:

Input: nums = [2,0,1]
Output: [0,1,2]


Constraints:

n == nums.length
1 <= n <= 300
nums[i] is either 0, 1, or 2.


Follow up: Could you come up with a one-pass algorithm using only constant extra space?
*/
#include <iostream>
using namespace std;
void userInput(int *&arr, int &n)
{
    int i = 0;
    while (i < n)
    {
        cin >> arr[i];
        i++;
    }
}
void sortColors(int *&arr, int &n)
{
    int i = 0;
    int j = n - 1;
    int index = 0;
    while (index <= j)
    {
        if (arr[index] == 0)
        {
            swap(arr[i], arr[index]);
            index++;
            i++;
        }
        else if (arr[index] == 2)
        {
            swap(arr[index], arr[j]);
            j--;
        }
        else
        {
            index++;
        }
    }
    for (int i = 0; i < n; i++)
    {
        cout << arr[i];
    }
}
int main()
{
    int n;
    cin >> n;
    int *arr = new int[n];
    userInput(arr, n);
    sortColors(arr, n);
}

// Approach - 1: 2 pointer approach
// time complexity: O(n)
// space Complexity: O(1)

// class Solution
// {
// public:
//     void sortColors(vector<int> &nums)
//     {
//         int i = 0;
//         int n = nums.size();
//         int index = 0;
//         int j = n - 1;
//         while (index <= j)
//         {
//             if (nums[index] == 0)
//             {
//                 swap(nums[i], nums[index]);
//                 index++;
//                 i++;
//             }
//             else if (nums[index] == 2)
//             {
//                 swap(nums[index], nums[j]);
//                 j--;
//             }
//             else
//             {
//                 index++;
//             }
//         }
//         cout << "[";
//         for (int i = 0; i < n - 1; i++)
//         {
//             cout << nums[i] << ",";
//         }
//         cout << nums[n - 1] << "]";
//     }
// };

// Approach - 2: Counting Based
// time complexity: O(n);
// space complexity: O(1);

// class Solution
// {
// public:
//     void sortColors(vector<int> &nums)
//     {
//         int n = nums.size();
//         int count1 = 0, count0 = 0, count2 = 0;
//         for (int i = 0; i < n; i++)
//         {
//             switch (nums[i])
//             {
//             case 0:
//                 count0++;
//                 break;
//             case 1:
//                 count1++;
//                 break;
//             case 2:
//                 count2++;
//                 break;
//             default:
//                 continue;
//             }
//         }
//         nums.clear();
//         while (count0-- > 0)
//         {
//             nums.push_back(0);
//         }
//         while (count1-- > 0)
//         {
//             nums.push_back(1);
//         }
//         while (count2-- > 0)
//         {
//             nums.push_back(2);
//         }
//         cout << "[";
//         for (int i = 0; i < n - 1; i++)
//         {
//             cout << nums[i] << ",";
//         }
//         cout << nums[n - 1] << "]";
//     }
// };