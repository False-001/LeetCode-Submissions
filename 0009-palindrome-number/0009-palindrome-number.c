bool isPalindrome(int x){
  long long  int rev=0,n1=x;
    while(x>0){
        int r=x%10;
     rev=rev*10+r;
        x=x/10;
    }
    if(n1==rev)return 1;
    else return 0;
}