import inet.applications.contract.IApp;

simple VdeSatSocketProbe like IApp
{
    parameters:
        @class(::inet::vdes::test::VdeSatSocketProbe);
    gates:
        input socketIn;
        output socketOut;
}
