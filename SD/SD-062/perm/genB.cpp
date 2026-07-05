#include<bits/stdc++.h>
using namespace std;
int main(){
  freopen("subb.in","w",stdout);
  int T=2;
  cout<<11<<" "<<T<<"\n";
  while(T--){
    int n=30000;
    cout<<n<<"\n";
    deque<int> Q;
    for(int i=0;i<n;i++)
      if(rand()%2)  Q.push_back(i);
      else  Q.push_front(i);
    for(int i=0;i<n;i++)
      cout<<Q[i]<<" ";
    cout<<"\n";
  }
}
