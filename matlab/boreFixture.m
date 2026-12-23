function s = boreFixture(fs)
% Shared three-section example from Louis Deng's HW6, after Gary P. Scavone.
if nargin == 0
    fs = 44100;
end
validateattributes(fs, {'numeric'}, {'real','finite','scalar','>=',32000,'<=',192000});
s.fs = fs;
% Allow the lowest mode to decay for at least 1.48 s before the FFT.
s.N = 2*ceil(32768*fs/44100);
s.f = (0:s.N/2) * (s.fs/s.N); % Include DC and Nyquist.
s.c = 347.23;
s.radius = [0.015 0.010 0.008];
s.delay = round([0.02 0.07 0.09] * s.fs / s.c); % one way
s.Zc = 1.1769 * s.c ./ (pi * s.radius.^2);
% Scavone's openpipe fit, 8 mm at 44.1 kHz.
% Substitute (q+w)/(1+w*q) for each unit delay q in the 44.1 kHz fit.
% This matches the C++ low-frequency delay approximation.
w = (44100-fs)/(44100+fs);
warp = [1 2*w w^2; w 1+w^2 w; w^2 2*w 1];
a = [1 -0.3801 0.0119]*warp;
s.a = a/a(1);
s.b = 0.98*[-0.221 -0.4108 0]*warp/a(1);
end
