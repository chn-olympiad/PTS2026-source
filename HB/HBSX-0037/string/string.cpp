#include<bits/stdc++.h>
using namespace std;
int fread()
{
    int xxx=0,www=1;char chhh=getchar();
    while(chhh<'0'||chhh>'9') www=chhh=='-'?-1:1,chhh=getchar();
    while(chhh>='0'&&chhh<='9') xxx=xxx*10+(chhh-'0'),chhh=getchar();
    return xxx*www;
}
char ch[110];
int aannss=1e9;
int kkk;
string ssss;
string sssss;
int check(int len)
{
    string ss="";
    int js=0;
    for(int i=1;i<=len;i++)
    {
        ss="";
        for(int j=i;j<=len;j++)
        {
            if(ch[j]!='0'&&ch[j]!='1') break; 
            ss=ss+ch[j];
    //    if(len==2) cout<<"DEBUG"<<ss<<endl;
            if(ss<sssss&&ss!="") js++;
            else break;
        }
    }
    if(js==kkk) return 1;
    return 0;
}
int flag=0;
void ddfs(int st,int xz)
{
    if(st>=xz)
    {
        if(check(st)==1)
        {
            flag=1;
            // aannss=min(aannss,st);
            // for(int i=1;i<=st;i++) cout<<ch[i];cout<<endl;
            if(st<aannss) 
            {
                aannss=st;
                ssss="";
                for(int i=1;i<=st;i++)
                {
                    ssss=ssss+ch[i];
                }
            }
            return ;
        }
    }
    if(st>15) return ;
    if(ch[st+1]!='#') 
    {ddfs(st+1,xz);
    return;
    }
    ch[st+1]='0';
    ddfs(st+1,xz);
    ch[st+1]='1';
    ddfs(st+1,xz);
    ch[st+1]='#';
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=fread(),T=fread();
    if(c<=6&&c>=4)
    {
        while(T--)
        {
            int n=fread();
            string s;
            int k=fread();
            cin>>s;
            if(k<(n*(n-1))/2)
            {
                cout<<"Impossible\n";
                continue;
            }
            int x=(n-1)*n/2;
            k-=x;
            int bs=k/(n-1);
            // string sssss="";
            // for(int i=1;i<=n+bs;i++)
            // sssss+="0";
            k-=bs*(n-1);
            // cout<<endl<<"DEBUG\n"<<bs<<endl;
            int kk=k;
            // cout<<kk<<endl;
            string ss="";
            string sss="";
            int l1,l2;
            int  jl=0;
            l2=1e9;
            for(int i=0;kk+(n-1)*i<x;i++)
            {
                ss="";
                k=kk+(i*(n-1));
                // cout<<k<<endl;
                 while(k!=0)
                {
                    // cout<<endl<<k<<endl;
                    ss+="1";
                    int pos=0;
                    for(int j=n-1;j>=2;j--)
                    {
                        if(j*(j-1)/2<=k)
                        {
                            pos=j-1;
                            break;
                        }
                    }
                    // cout<<1;
                    for(int j=1;j<=pos;j++)
                    ss+="0";
                    k-=(pos*(pos+1)/2);
                }
                l1=ss.size();
                // cout<<ss<<endl;
                if(l1-i<l2-jl)
                {
                    l2=l1,jl=i,sss=ss;
                    // cout<<jl<<' '<<sss<<endl;
                }
                k=kk;
            }
            // while(kk!=0)
            // {
            //     sss+="1";
            //     int pos=0;
            //     for(int i=n-1;i>=2;i--)
            //     {
            //         if(i*(i-1)/2<=kk)
            //         {
            //             pos=i-1;
            //             break;
            //         }
            //     }
            //     for(int i=1;i<=pos;i++)
            //     sss+="0";
            //     kk-=(pos*(pos+1)/2);
            // }
            // int l1=ss.size();
            // int l2=sss.size();
            // if(l1<l2) cout<<ss;
            // else cout<<sss;
            // cout<<"DEBUG"<<n+bs-jl-1<<endl;
            for(int i=1;i<=n+bs-jl-1;i++)
            cout<<0;
            cout<<sss;
            cout<<endl;
        }
    }
    else
    {
        while(T--)
        {
            int n=fread();
            kkk=fread();
            string s;
            cin>>s;
            sssss=s;
            int l=s.size();
            for(int i=1;i<=15;i++) ch[i]='#';
            for(int i=1;i<=15-l+1;i++)
            {
                ch[i-1]='#';
                for(int j=i;j<=i+l-1;j++)
                {
                    ch[j]=s[j-i];
                }
                // for(int j=1;j<=15;j++)
                // cout<<ch[j];cout<<endl;
                ddfs(0,i+l-1);
            }
            if(aannss==1000000000||flag==0||ssss=="") cout<<"Impossible\n";
            else cout<<ssss<<endl;
            ssss="";
            aannss=1e9;
            flag=0;
        }
    }
    return 0;
}