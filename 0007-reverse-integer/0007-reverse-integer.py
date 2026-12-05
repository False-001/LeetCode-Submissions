class Solution(object):
    def reverse(self, x):
        """
        :type x: int
        :rtype: int
        """
        if x<0:
            sign = -1
        else:
            sign = 1
        absofx = (abs(x))
        reversednum = int((str(absofx)[::-1]))
        reversednum = reversednum*sign

        if reversednum < -2**31 or reversednum > 2**31 - 1:
            return 0
        else :
        
            return reversednum