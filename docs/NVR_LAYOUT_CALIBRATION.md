# NVR layout and calibration example

The tested NVR was simplified to four pages only:

1. Doorbells
2. North / West
3. South / East
4. Garage

Removing unused pages makes left/right arrow navigation deterministic.

## 4-grid absolute centers

```text
top-left      X=8192   Y=8192
top-right     X=24576  Y=8192
bottom-left   X=8192   Y=24576
bottom-right  X=24576  Y=24576
```

## Borderless live-view arrows

```text
left arrow    X=1000   Y=16384
right arrow   X=31770  Y=16384
```

The arrow values were deliberately moved slightly inward from the extreme circle edge for more reliable clicking.

## Doorbell page in the tested setup

At the time of testing:
- top-left: empty (one doorbell temporarily absent/offline)
- top-right: active doorbell
- bottom-left: active doorbell
- bottom-right: empty

Therefore the current `wakeDoorbells()` function clicks top-right and bottom-left only.

If you use three or four active doorbell tiles, adapt that function.
