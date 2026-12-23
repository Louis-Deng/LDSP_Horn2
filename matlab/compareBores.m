function unitResponse = compareBores(fs)
% Compare matched transfer functions without graphics or audio.
% Return the normalized waveguide response for C++ comparison.
if nargin == 0
    fs = 44100;
end
s = boreFixture(fs);
[Zm, hm, fm] = hw6q1('iir', fs);
[Zw, hw, fw] = hw6q2(fs);
[Zpoly, hpoly] = hw6q1('polynomial', fs);
assert(isequal(fm, fw) && numel(fm) == s.N/2+1 && abs(fm(end)-fs/2) < 1e-9);
assert(numel(hm) == s.N && numel(hw) == s.N);
assert(all(isfinite([Zpoly hpoly])));
unitResponse = hw/s.Zc(1);
firstEcho = 1 + 2*s.delay(1);
assert(unitResponse(1) == 1 && all(unitResponse(2:firstEcho-1) == 0));
assert(abs(unitResponse(firstEcho) - 2*5/13) < 1e-12);
% Matrix IFFT is periodic. Q2 stops after N samples, leaving a small tail.
spectralError = max(abs(Zm-Zw))/s.Zc(1);
impulseError = max(abs(hm-hw))/s.Zc(1);
fprintf('%g Hz peak normalized errors, complex spectrum %.4g, impulse %.4g\n', fs, spectralError, impulseError);
assert(spectralError < 1e-7 && impulseError < 1e-9);
end
