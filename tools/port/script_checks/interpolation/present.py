"""Measure primary present calls on the render worker in a windowed run.

Set AURORA_TRACE_PRESENT=1. Use the packet range in the log. This is a
CPU-side timing check. It cannot observe the compositor or screen refresh.
"""
import argparse
from math import ceil
from pathlib import Path
import re


ROW = re.compile(r'present: packet (\d+) frame (\d+) samples (\d+) endpoint ([01]) sample (\d+) ns (\d+)')


def report(path, start, end):
    packets = {}
    with path.open(errors='replace') as log:
        for line in log:
            match = ROW.fullmatch(line.rstrip())
            if not match:
                continue
            packet, frame, count, endpoint, sample, ns = map(int, match.groups())
            if start <= packet <= end:
                packets.setdefault(packet, []).append((frame, count, endpoint, sample, ns))
    if not packets:
        raise ValueError('No matching presents. Use AURORA_TRACE_PRESENT=1 with a window.')
    previous = None
    stamps = []
    intervals = []
    dropped = failed = active = slots = 0
    for packet, rows in packets.items():
        frame, count, endpoint = rows[0][:3]
        expected = list(range(1, count+1)) + ([0] if endpoint else [])
        samples = [row[3] for row in rows]
        if (any(row[:3] != rows[0][:3] for row in rows) or samples[-1] != expected[-1]
                or samples != [s for s in expected if s in samples]):
            raise ValueError(f'Unexpected samples on packet {packet}: {samples}, expected {expected}')
        active += int(count > 0)
        slots += len(expected)
        dropped += len(expected) - len(samples)
        for *_, ns in rows:
            if ns == 0:
                failed += 1
                previous = None
                continue
            if stamps and ns <= stamps[-1]:
                raise ValueError(f'Non-increasing time on packet {packet}')
            stamps.append(ns)
            if (previous is not None and count and previous[1] and packet - previous[0] in (0, 1)):
                intervals.append((ns - previous[2]) / 1e6)
            previous = packet, count, ns
    if len(stamps) < 2:
        raise ValueError('Need two successful presents')
    print(f'{len(packets)} packets, {active} with replay, {slots} planned, {dropped} expired, {failed} failed')
    print(f'{len(stamps)} successful presents, {(len(stamps)-1)*1e9/(stamps[-1]-stamps[0]):.2f}/s over range')
    if intervals:
        intervals.sort()
        def percentile(p):
            return intervals[ceil(p*len(intervals))-1]
        print(f'{len(intervals)} intervals on contiguous replay packets, '
              f'p50 {percentile(.5):.2f}, p95 {percentile(.95):.2f}, p99 {percentile(.99):.2f} ms, '
              f'max {intervals[-1]:.2f} ms')
    if failed:
        raise ValueError('Primary present failed or was skipped by the surface')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('start', type=int)
    parser.add_argument('end', type=int)
    args = parser.parse_args()
    if not 1 <= args.start < args.end:
        parser.error('Choose an increasing packet range')
    report(args.log, args.start, args.end)
