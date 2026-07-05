#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t)
{
    return;
}
vector<int> perm(int n)
{
    vector<int> answer;
    if(n<=10)
    {
        int a[10];
        for(int i=0; i<10; i++)a[i]=i;
        int b[10][10];
        for(int i=0; i<n; i++)
        {
            for(int j=i; j<n; j++)
            {
                b[i][j]=query(i,j);
            }
        }
        while(true)
        {
            bool pass=true;
            for(int i=0; i<n; i++)
            {
                for(int j=i; j<n; j++)
                {
                    int s[10];
                    for(int k=i; k<=j; k++)
                    {
                        s[a[k]]=1;
                    }
                    int p;
                    for(p=0; s[p]==1; p++);
                    if(p!=b[i][j])pass=false;
                }
            }
            if(pass)break;
            next_permutation(a,a+n);
        }
        for(int i=0; i<n; i++)
        {
            answer.push_back(a[i]);
        }
    }
 /*   else
    {
        int history[600000][3],a[30000],zero,i=0;
        int sets[30000];
        memset(a,-1,sizeof(a));
        bool foundzero=false;
        history[0][0]=query(0,n/2);
        history[0][2]=n/2;
        while(true)
        {
            if(foundzero=false)
            {
                if(history[i-1][0]==0&&history[i-1][2]-history[i-1][1]>1)
                {
                    history[i][1]=history[i-1][2];
                    history[i][2]=min((history[i-1][2]*2-history[i-1][1]),n)
                    history[i][0]=query(history[i][1],history[i][2]);
                }
                else if(history[i-1][0]==0){
                    history[i][1]=history[i-1][2];
                    history[i][2]=min(history[i-1][2]+1,n);
                    history[i][0]=query(history[i][1],history[i][2]);
                    foundzero=true;
                    if(history[i][0]==0)zero=history[i-1][1];
                    else{
                        zero=history[i-1][2];
                        if(history[i][0]==2)a[history[i][2]]=1;
                    }
                }
                else if(history[i-1][2]-history[i-1][1]>1){
                    history[i][1]=history[i-1][1];
                    history[i][2]=(history[i-1][2]+history[i-1][1])/2;
                    history[i][0]=query(history[i][1],history[i][2]);
                }
                else {
                    history[i][1]=max(0,history[i-1][1]-1);
                    history[i][2]=history[i-1][1];
                    history[i][0]=query(history[i][1],history[i][2]);
                    if(history[i][0]==0)zero=history[i-1][2];
                    else{
                        zero=history[i-1][1];
                        if(history[i][0]==2)a[history[i][1]]=1;
                    }
                }
            }
            else {
                break;
            }
            i++;
        }
        for(i;i>=0;i--){
            if(history[i][1]==zero)sets[history[i][2]]=history[i][0];
            if(history[i][2]==zero)sets[history[i][1]]=history[i][0];
        }
        for(i=0;i<n;i++){
            if(sets[i]==0&&i<zero)sets[i]=query(i,zero);

        }
    }*/
    return answer;
}
