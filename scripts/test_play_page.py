#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its menu. The circle is given to an easy computer.
After clicking on a square, there must be a cross
and the computer must put a circle somewhere.
After pressing Escape, the menu must be shown again.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
MAX_DIFFERENCE = 0.02


def find_pictures(shot, name):
    """Get the centers of all places with this picture."""
    picture = cv2.imread(f"{name}.png", cv2.IMREAD_UNCHANGED)
    # Ignore the pixels that are transparent
    mask = (picture[:, :, 3] > 250).astype(numpy.uint8)
    differences = cv2.matchTemplate(shot, picture[:, :, :3],
                                    cv2.TM_SQDIFF_NORMED, mask=mask)
    ys, xs = numpy.nonzero(differences < MAX_DIFFERENCE)
    centers = []
    for x, y in zip(xs.tolist(), ys.tolist()):
        center = (x + picture.shape[1] // 2, y + picture.shape[0] // 2)
        if all(abs(center[0] - a) + abs(center[1] - b) > 20
               for a, b in centers):
            centers.append(center)
    return centers


def read_board(shot):
    """Get the squares: X, O or -. None if the board is not shown."""
    height, width = shot.shape[:2]
    is_black = shot.max(axis=2) < 50
    is_white = shot.min(axis=2) > 250
    if (is_black | is_white).mean() < 0.95 or is_black.mean() < 0.05:
        return None
    board = ""
    for y in range(3):
        for x in range(3):
            middle_y = (2 * y + 1) * height // 6
            middle_x = (2 * x + 1) * width // 6
            size = min(width, height) // 9
            square = is_black[middle_y - size:middle_y + size,
                              middle_x - size:middle_x + size]
            if is_black[middle_y, middle_x]:
                board += "X"
            else:
                board += "O" if square.mean() > 0.1 else "-"
    return board


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 1200})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def wait_for(what, read, is_good):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            value = read(screenshot())
            while time.time() < deadline and not is_good(value):
                time.sleep(0.1)
                value = read(screenshot())
            assert is_good(value), f"No {what}, but {value}"
            print(f"  {value}")
            return value

        def click(x, y):
            frame.click(position={"x": x, "y": y})

        def wait_for_menu(n_humans):
            return wait_for(f"the menu with {n_humans} humans",
                            lambda shot: find_pictures(shot, "TicTacToeHuman"),
                            lambda places: len(places) == n_humans)

        humans = sorted(wait_for_menu(2))
        assert not errors, errors
        print("Letting an easy computer play the circle")
        click(*humans[1])
        wait_for_menu(1)
        picture = wait_for(
            "the picture of the menu",
            lambda shot: find_pictures(shot, "TicTacToeModern"),
            lambda places: len(places) == 1)[0]
        cross = wait_for("the cross in the menu",
                         lambda shot: find_pictures(shot, "TicTacToeX"),
                         lambda places: len(places) == 1)[0]
        print("Clicking 'Start', which is between these")
        click(picture[0], (picture[1] + 51 + cross[1] - 25) // 2)
        wait_for("an empty board", read_board,
                 lambda board: board == "-" * 9)
        size = frame.bounding_box()
        click(size["width"] / 2, size["height"] / 2)
        wait_for("a cross in the middle", read_board,
                 lambda board: board and board[4] == "X")
        wait_for("a circle of the computer", read_board,
                 lambda board: board and board.count("O") == 1)
        assert not errors, errors
        page.keyboard.press("Escape")
        wait_for_menu(1)
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
