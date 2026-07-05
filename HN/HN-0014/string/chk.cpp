#include<bits/stdc++.h>
#include<sys/time.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    ifstream in("string7.in",ios::in);
    ifstream out("1.out",ios::in);
    ifstream ans("string7.ans",ios::in);
    int c,t;
    in>>c>>t;
    while(t--)
    {
        int n,m;string s;
        in>>n>>m>>s;
        string t1,t2;
        out>>t1;ans>>t2;
        if(t1.size()!=t2.size())
        {
            cout<<"WA1\n";
            continue;
        }
        if(t1[0]=='I'||t2[0]=='I')
        {
            if(t1!=t2)
            {
                cout<<"WA2\n";
                continue;
            }
            cout<<"AC\n";
            continue;
        }
        bool flag=0;
        int sum=0;
        for(int i=0;i<t1.size();i++)
        {
            int j=0;
            while(j<n&&i+j<t1.size()&&s[j]==t1[i+j]) j++;
            flag|=j==n;
            if(j==n) sum+=n-1,flag=1;
            else if(s[j]=='1') sum+=t1.size()-i;
            else sum+=j;
        }
        if(sum!=m) cout<<"WA3\n";
        else cout<<"AC\n";
    }
    return 0;
}