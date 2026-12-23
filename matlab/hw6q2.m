function [Zin, p, f] = hw6q2(fs)
% Louis Deng, adapted from Gary P. Scavone's ZinWaveguide.m.
% Kelly-Lochbaum pressure scattering with a stateful open-end filter.
if nargin < 1
    fs = 44100;
end
s = boreFixture(fs);
f = s.f;
R = diff(s.Zc) ./ (s.Zc(2:end) + s.Zc(1:end-1));
forward = zeros(3,max(s.delay));
backward = forward;
pointer = ones(1,3);
state = [0 0];
p = zeros(1,s.N);
for n = 1:s.N
    % Snapshot both incident waves before overwriting any delay slot.
    idx = (1:3) + 3*(pointer-1);
    x = forward(idx);
    y = backward(idx);
    inlet = y(1) + s.Zc(1)*(n == 1); % unit inlet volume-flow impulse
    p(n) = inlet + y(1);
    reflection = R .* (x(1:2) - y(2:3));
    % Transposed direct form II, with both states carried to the next tick.
    outlet = s.b(1)*x(3) + state(1);
    state(1) = s.b(2)*x(3) - s.a(2)*outlet + state(2);
    state(2) = s.b(3)*x(3) - s.a(3)*outlet;
    forward(idx) = [inlet x(1:2)+reflection];
    backward(idx) = [y(2:3)+reflection outlet];
    pointer = mod(pointer,s.delay) + 1;
end
spectrum = fft(p);
Zin = spectrum(1:numel(f));
if nargout == 0
    plotBore(s, Zin, p, 'Waveguide / iir');
end
end
