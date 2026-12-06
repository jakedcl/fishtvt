# captures

Put sonar captures from `app/sonar_check.py` here, for example:

```bash
python app/sonar_check.py --seconds 5 --save captures/tub.npy
```

**Rule:** `.npy` files stay on your machine. They are gitignored so they are not committed by accident.

To share a small capture in a pull request on purpose, force-add it:

```bash
git add -f captures/tub.npy
```

Do not commit large dumps.
