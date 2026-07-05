#include<iostream>
#include<string>
#include<vector>
using namespace std;

int main(){
    string X, Y;
    
    cout<<"Enter string X: ";
    cin>>X;
    cout<<"Enter string Y: ";
    cin>>Y;
    
    int m = X.length();
    int n = Y.length();
    
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    
    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= n; j++){
            if(X[i-1] == Y[j-1]){
                dp[i][j] = dp[i-1][j-1] + 1;
            } 
            else{
                if(dp[i-1][j] > dp[i][j-1]){
                    dp[i][j] = dp[i-1][j];
                } 
                else{
                    dp[i][j] = dp[i][j-1];
                }
            }
        }
    }
    
    int lcsLength = dp[m][n];
    
    string lcs = "";
    int i = m, j = n;
    
    while(i > 0 && j > 0){
        if(X[i-1] == Y[j-1]){
            lcs = X[i-1] + lcs;
            i--;
            j--;
        } 
        else if(dp[i-1][j] > dp[i][j-1]){
            i--;
        } 
        else{
            j--;
        }
    }
    
    cout<<"Length of LCS: "<<lcsLength<<endl;
    cout<<"LCS: "<<lcs<<endl;
    
    return 0;
}