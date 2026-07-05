#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>


using namespace std;


template<typename T>inline void read(T &x){
  x=0;int f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}


// 我当然知道来不及了。对你说再见。

// what can i say

// user yes_NT(1396995) out. 

// 感谢一道叫做 sale 的题让我苟活到了现在。  
