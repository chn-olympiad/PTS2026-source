#include<bits/stdc++.h>
#define ll long long
using namespace std;
string A[4]={"a[j+g+h]","a[g+h]","M-a[j+g+h]","M-a[g+h]"},B[2]={"t","M-t"};
int main(){
	freopen("ntt.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	for(ll l=0;l<2;l++)
	for(ll i=0;i<2;i++)
	for(ll j=0;j<4;j++)
	for(ll k=0;k<2;k++)
	for(ll g=0;g<4;g++)
	for(ll h=0;h<2;h++)
	if(j/2+k<2)if(g/2+h<2)
	cout<<"// t=w[i*h]*"<<A[l]<<"%M;"<<A[i]<<"=("<<A[j]<<"+"<<B[k]<<")%M;"<<A[i^1]<<"=("<<A[g]<<"+"<<B[h]<<")%M;\n";
}