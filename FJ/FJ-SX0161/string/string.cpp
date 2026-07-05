#include<bits/stdc++.h>
using namespace std;
int n,k;
string str;
main()
{
    ifstream cin("string.in",ios::in);
    ofstream cout("string.out",ios::out);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        if(judge(op,myop)==-1)
        {
            cout<<"You Win!"<<endl;
            goto Start;
        }
        else if(judge(op,myop)==1)
        {
            cout<<"You Lose!"<<endl;
            goto Start;
        }
        if(judge(op,myop)==-1)
        {
            cout<<"You Win!"<<endl;
            goto Start;
        }
        else if(judge(op,myop)==1)
        {
            cout<<"You Lose!"<<endl;
            goto Start;
        }         string ans="Impossible";
            for(int len=str.size();len<=15;len++)
            for(int i=0;i<(1<<len);i++)
            {
                string moca="";
                for(int j=0;j<len;j++)
                    if(i&(1<<j)) moca+="1";
                    else moca+="0";
                if(moca.find(str,0)!=-1)
                {
                    int cnt=0;
                    for(int i=0;i<len;i++)
                        for(int j=i;j<len;j++)
                            if(moca.substr(i,j-i+1)<str) cnt++;
                    if(cnt==k)
                    {
                        ans=moca;
                        goto End;
                    }
                }
            }
            End:;
            cout<<ans<<endl;
        }
        else cout<<"Impossible"<<endl;
    }
}