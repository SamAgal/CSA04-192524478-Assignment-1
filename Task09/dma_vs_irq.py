size = 2 * 1024**3          # 2 GiB recording
irq = size // 4             # one interrupt per 4-byte word
print(f"interrupt-driven: {irq:,} interrupts, {irq*2e-6:.1f} s CPU ({irq*2e-6/60:.1f} min)")
blocks = size // 1024**2    # DMA with one completion interrupt per 1 MiB block
print(f"DMA, 1 MiB blocks: {blocks:,} interrupts, {blocks*2e-6*1000:.2f} ms CPU")
rate = 600 * 4e6 / 8        # assumption: 600 cameras at 4 Mbit/s
print(f"600 cameras: {rate/1e6:.0f} MB/s; word interrupts need {rate/4*2e-6:.0f} CPU-seconds per second")
print(f"storage: {rate*86400/1e12:.1f} TB/day, {rate*86400*30/1e12:.0f} TB for 30 days")
