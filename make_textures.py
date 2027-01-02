# يولد الخامات (sand.png / rock.png) برمجيا. يحتاج: pip install numpy pillow
import numpy as np
from PIL import Image

N = 512
rng = np.random.default_rng(7)
y, x = np.mgrid[0:N, 0:N] / N

def noise(cut):
    f = np.fft.fftfreq(N) * N
    k = np.hypot(*np.meshgrid(f, f))
    r = np.fft.ifft2(np.fft.fft2(rng.standard_normal((N, N))) * np.exp(-(k / cut) ** 2)).real
    return r / r.std()

def save(name, base, value):
    img = np.clip(np.array(base) + value[..., None], 0, 255).astype(np.uint8)
    Image.fromarray(img).save("Textures/" + name)

ripple = np.sin(2 * np.pi * (9 * y + 0.25 * noise(5)))
save("sand.png", (214, 186, 128), 10 * ripple + 9 * noise(12) + 11 * noise(150))
save("rock.png", (112, 104, 116), 22 * noise(10) + 14 * noise(40) + 8 * noise(160))
