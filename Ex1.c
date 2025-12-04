int isPalindrome(int x) {
    if (x<0) {
      printf("false");
      return 0;
    }
    int a[10],count=0;;
    int temp = x;
    while (temp>0) {
      a[count] = temp%10;
      temp = temp /10;
      count++;
    }
    for (int i=0;i<count/2;i++) {
      if (a[i] != a[count-i-1]) {
        printf("false");
        return 0;
      }
    }
    printf("true");
    return 1;
}
