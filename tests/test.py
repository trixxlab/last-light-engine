# SPDX-License-Identifier: MIT
"""Black-box checks with the Python standard library. Run with make test."""
import os
import subprocess
import sys
import unittest

executable = sys.argv.pop(1)
env = dict(os.environ)
env.pop("CLAY", None)


def run(*args, clay=False):
    return subprocess.check_output(
        [executable, *map(str, args)], env=dict(env, CLAY="1") if clay else env
    )


class RendererTest(unittest.TestCase):
    def test_bad_arguments(self):
        for args in [[], ["128oops", 1], [0, 0], [4097, 0], [400, -1], [400, 0, 0]]:
            with self.subTest(args=args):
                proc = subprocess.run([executable, *map(str, args)], capture_output=True)
                self.assertEqual(proc.returncode, 1)
                self.assertEqual(proc.stdout, b"")
                self.assertIn(b"Usage:", proc.stderr)

    def test_small_frame(self):
        header = b"P6\n64 36\n255\n"
        picture = run(64, 0)
        self.assertTrue(picture.startswith(header))
        self.assertEqual(len(picture) - len(header), 64 * 36 * 3)
        self.assertGreater(len(set(picture[len(header):])), 50)

    def test_animation_and_replay(self):
        pixels = 320 * 180 * 3
        frames = run(320, 13, 3)
        self.assertEqual(len(frames), 3 * pixels)
        self.assertNotEqual(frames[:pixels], frames[pixels:2 * pixels])
        self.assertEqual(run(320, 14), b"P6\n320 180\n255\n" + frames[pixels:2 * pixels])

    def test_clay(self):
        self.assertNotEqual(run(192, 7), run(192, 7, clay=True))


if __name__ == "__main__":
    unittest.main()
