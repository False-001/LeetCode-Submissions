class Cashier(object):
    def __init__(self, n, discount, products, prices):
        self.n = n
        self.discount = discount
        self.customer_count = 0
        self.price_map = dict(zip(products, prices))

    def getBill(self, product, amount):
        self.customer_count += 1
        total = 0
        for prod_id, qty in zip(product, amount):
            total += self.price_map[prod_id] * qty
        if self.customer_count % self.n == 0:
            total = total * ((100 - self.discount) / 100.0)
        return float(total)