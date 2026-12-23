import numpy as np

def gen_tone(
    duration:float, 
    fcarrier:float, 
    fsamp:float, 
    phi:float=0.0,
    awgn:bool=False,
    seed:int=12345,
):
    '''
    phi = phase shift
    fcarrier = carrier frequency
    fsamp = sample frequency / sample rate
    '''
    
    amp = 1.0
    snr_db = 20.0

    n = np.arange(int(duration * fsamp))
    tarr = n / fsamp


    a = 2**14

    # Make complex valued tone signal.
    # wt = ( 2pi fc n ) / fs
    phase = 2*np.pi * fcarrier * tarr
    iq = amp * np.exp( 1j * (phase + phi) )

    if awgn:
        rng = np.random.default_rng(seed)
        sig_pow = np.mean(np.abs(iq)**2)
        noise_pow = sig_pow / 10**(snr_db / 10)

        noise = np.sqrt(noise_pow / 2) * rng.standard_normal(len(iq)) + 1j*rng.standard_normal(len(iq))

        iq += noise


    return iq

if __name__ == '__main__':
    from pathlib import Path

    duration = 5
    fcarrier = 100e3
    fsamp = 1e6
    iq = gen_tone(
        duration, 
        fcarrier,
        fsamp,
        awgn=True,
    )

    outdir = Path('gen_sig', 'out')
    outdir.mkdir(parents=True, exist_ok=True)
    output = outdir / 'test_iq.cf32'
    iq.astype('<c8').tofile(output)

    print(f'Saved {len(iq)} samples to {output}.')
    print(f'Sample rate: {fsamp / 1e6} MS/s')
    print(f'File size: {output.stat().st_size / 1e6:.2f} MB')



