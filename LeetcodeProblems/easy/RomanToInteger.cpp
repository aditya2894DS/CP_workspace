#include <bits/stdc++.h>
using namespace std;

void romanToInteger(string s)
{

        
        // create var "sum" to store the cumulative decimal value
	int sum;
        // loop thru the array
		for(int i=0;i<s.size();i++){
            // if first three elements are the same
            if(s[i] == s[i+1] == s[i+2]){
            	return sum = s[i] + s[i+1] + s[i+2]; // add the decimal value of element to sum
            }
            // if first four elements are thae same
            if(s[i] == s[i+1] == s[i+2] == s[i+3]){
            	return -1;
            }
            // if first two elements are same 
	            // if third element is greater
            	if(s[i] == s[i+1] && s[i] < s[i+2]){
            		return -1;
            	}
	            // if third element is lesser
	            if(s[i] == s[i+1] && s[i] > s[i+2]){
	            	return s[i]+s[i+1] - s[i+2];
	            }
	        // if first el is not same as second el
	            // if first is greater
	            if(a[i]>a[i+1]){
	            	return a[i]+a[i+1];
	            }
	            // if first is lesser
	            if(a[i]<a[i+1]){
	            	return a[i]-a[i+1];
	            }
		}
    }

int main()
{
	romanToInteger("IIXIV");

	return 0;
}