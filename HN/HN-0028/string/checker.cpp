#include<bits/stdc++.h>
#define reg register
#define ll long long
#define mp make_pair
#define pi pair<int,int>
#define db double
#define il inline
using namespace std;
il int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return x*f;
}
il string reads(){
    string res="#";
    char ch=getchar();
    while(ch!='0'&&ch!='1')ch=getchar();
    while(ch=='0'||ch=='1')res+=ch,ch=getchar();
    return res;
}
il string readss(){
    string res="#";
    char ch=getchar();
    while(ch!='0')ch=getchar();
    while(ch=='0')res+=ch,ch=getchar();
    return res;
}
signed main(){
    freopen("string.out","r",stdin);
    string s=reads();
    cout<<s.length()-1<<'\n';
    return 0;
}
