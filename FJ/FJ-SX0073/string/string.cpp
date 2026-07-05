#include<iostream>
#include<string>
#include<algorithm>
#define N 200
using namespace std;
int va;
string stA[100000];
inline void dfs(int len,int x,string s)
{ if(x>=len)
    { stA[++va]=s;
      return;
    }
  string s1=s,s2=s;
  s1+='0',s2+='1';
  dfs(len,x+1,s1);
  dfs(len,x+1,s2);
}
inline void preA()
{ for(int i=1;i<=15;i++) dfs(i,0,"");
}
inline bool check_st(const string &s,const string &t)
{ int n=(int)s.size(),m=(int)t.size();
  if(n>m) return false;
  for(int i=0;i<=m-n;i++)
    { string h="";
      for(int j=i;j<=i+n-1;j++) h+=t[j];
      if(s==h) return true;
    }
  return false;
}
inline int count(const string &s,const string &t)
{ int m=(int)t.size(),ans=0;
  for(int l=0;l<m;l++)
    for(int r=l;r<m;r++)
      { string h="";
        for(int i=l;i<=r;i++) h+=t[i];
        if(h<s) ans++;
      }
  return ans;
}
int v[N];
string t1,t2;
signed main()
{ freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  ios::sync_with_stdio(false);
  int c,T;
  cin>>c>>T;
  preA();
  while(T--)
    { int n,k;
      cin>>n>>k;
      string s;
      cin>>s;
      if(c<=3)
        { bool flag=false;
          for(int i=1;i<=va;i++)
            { string t=stA[i];
              if(!check_st(s,t)) continue;
              int num=count(s,t);
              if(num==k) { cout<<t<<endl,flag=true; break; }
            }
          if(!flag) cout<<"Impossible"<<endl;
          continue;
        }
      if(c<=6)
        { int low=(n*(n+1))/2-1;
          if(k<low) { cout<<"Impossible"<<endl; continue; }
          string t=s;
          for(int i=0;i<n;i++) v[i]=min(i+1,n-1);
          int len=n,num=low;
          while(num<k)
            { int add=1;
              for(int i=len-n+1;i<len;i++)
                { string h="";
                  for(int j=i;j<len;j++) h+=t[j];
                  h+='0';
                  if(h<s) add++;
                }
              len++;
              if(num+add<=k) num+=add,t+='0',v[len-1]=add;
              else t+='1',v[len-1]=0;
            }
          for(int i=len-2;i>=max(len-15,n-1);i--)
            { t1="";
              for(int j=0;j<=i;j++) t1+=t[j];
              int val=0;
              for(int j=i+1;j<len;j++) val+=v[j];
              for(int j=1;j<=va;j++)
                { t2=stA[j];
                  int lent=(int)t2.size();
                  if(lent+1>=len-i-1) break;
                  int num=count(s,t2);
                  if(num==val) { t=t1+'1'+t2; break; }
                }
            }
          cout<<t<<endl;
          continue;
        }
    }
}
/*
g++ -std=c++14 -O2 -o string string.cpp
./string
diff string1.ans string1.out
diff string2.ans string2.out
*/