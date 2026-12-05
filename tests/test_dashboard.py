import unittest
from tools.dashboard import parse, render

class TestDashboard(unittest.TestCase):
    def test_valid(self):
        r = parse("AIRSCAN1,32,65535,999999,0,3,24\n")
        self.assertEqual(r["channels"], 32)
        self.assertIn("65535", render([r]))
    def test_invalid(self):
        for x in ["", "AIRSCAN1,33,1,80,0,0,0", "AIRSCAN1,2,1,-1,0,0,0",
                  "AIRSCAN1,2,1,80,0,4,0", "AIRSCAN1,2,1,80,0,0,25",
                  "AIRSCAN1,2,1,80,0,0,<script>", "AIRSCAN1,2,1,80,0,0,0,1"]:
            self.assertIsNone(parse(x))
    def test_empty(self):
        self.assertIn("Platné snímky: 0", render([]))
