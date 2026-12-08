class Solution(object):
    def countDaysTogether(self, arriveAlice, leaveAlice, arriveBob, leaveBob):
        days_in_months = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
        def dateToDayOfYear(date_str):
            month, day = map(int, date_str.split('-'))
            return sum(days_in_months[:month - 1]) + day
        start_a = dateToDayOfYear(arriveAlice)
        end_a = dateToDayOfYear(leaveAlice)
        start_b = dateToDayOfYear(arriveBob)
        end_b = dateToDayOfYear(leaveBob)
        overlap_start = max(start_a, start_b)
        overlap_end = min(end_a, end_b)
        return max(0, overlap_end - overlap_start + 1)