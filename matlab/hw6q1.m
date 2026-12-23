function [Zin, h, f] = hw6q1(termination, fs)
% Louis Deng, adapted from Gary P. Scavone's ZinMatrix.m.
% hw6q1() plots the polynomial radiation model. Pass 'iir' for Q2 parity.
if nargin == 0
    termination = 'polynomial';
end
if nargin < 2
    fs = 44100;
end
s = boreFixture(fs);
f = s.f;
omega = 2*pi*f/s.fs;
switch termination
    case 'polynomial'
        ka = 2*pi*f*s.radius(end)/s.c;
        [r, ell] = reflpoly(ka);
        R = -0.98 * r .* exp(-2i*ka.*ell);
    case 'iir'
        q = exp(-1i*omega);
        R = (s.b(1) + s.b(2)*q + s.b(3)*q.^2) ./ (1 + s.a(2)*q + s.a(3)*q.^2);
    otherwise
        error('Expected polynomial or iir termination.');
end
Zin = s.Zc(end) * (1+R) ./ (1-R);
for section = numel(s.delay):-1:1
    phase = omega * s.delay(section);
    A = cos(phase);
    B = 1i * s.Zc(section) * sin(phase);
    C = 1i * sin(phase) / s.Zc(section);
    Zin = (A.*Zin + B) ./ (C.*Zin + A);
end
% Self-conjugate bins must be real for a sampled real impulse response.
Zin([1 end]) = real(Zin([1 end]));
h = real(ifft([Zin conj(Zin(end-1:-1:2))]));
if nargout == 0
    plotBore(s, Zin, h, ['Matrix / ' termination]);
end
end
