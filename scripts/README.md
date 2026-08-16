# Scripts

| Script | |
| --- | --- |
| [mass_budget.py](mass_budget.py) | Curb / GVW / ramp torque |
| [render_gifs.py](render_gifs.py) | README motion GIFs from `hardware/photos` |
| [prepare_photos.py](prepare_photos.py) | Resize JPEGs for GitHub |

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install pillow
python scripts/prepare_photos.py
python scripts/render_gifs.py
python scripts/mass_budget.py
```
