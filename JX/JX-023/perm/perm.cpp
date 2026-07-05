//Reimu and Marisa are playing a game guessing permutations.

#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int query(int,int);

void init(int c,int t){
}
int st[1000005];
int p[1000005],s[1000005];
vector<int> perm(int n){
  for (int i=0;i<n;i++)p[i]=s[i]=st[i]=0;
  p[n-1]=s[0]=n;
  int pos0=0;
  for (int i=n-2;i>=0;i--){
    p[i]=query(0,i);
    if (p[i]==0){
      pos0=i+1;
      break;
    }
  }
  //here,we must have been get the pos of 0.
  //we have used min(n-1,n-pos0) operations.
  //we do not need to ask query(0,n-1).
  //so we need more pos0 operations to get s,then we use n operations.
  for (int i=pos0;i>=1;i--){
    s[i]=query(i,n-1);
  }
  //then construct time.
  vector<int> ans;
  for (int i=0;i<n;i++)ans.push_back(-1);
  ans[pos0]=0;
  for (int i=0;i<n-1;i++){
    if (p[i]<p[i+1])ans[i+1]=p[i];
  }
  for (int i=0;i<n-1;i++){
    if (s[i+1]<s[i])ans[i]=s[i+1];
  }
  set<int> S;
  for (int i=0;i<n;i++){
    if (ans[i]==-1)S.insert(i);
    else st[ans[i]]=1;
  }
  int j=n;
  for (int i=0;i<n;i++){
    while (j>0&&s[j-1]<i)j--;
    if (!st[i]){
      auto it=S.lower_bound(j-1);
      ans[*it]=i;
      S.erase(it);
    }
  }
  return ans;
}
